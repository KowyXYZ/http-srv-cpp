# http-srv-cpp

A small HTTP server in C++. No framework. It opens one TCP socket, reads one raw request, chooses a reply, and writes that reply back.

## First file

`main.cpp` is the entry point. `main` only constructs `HTTPLIB::testserver`. The constructor calls `launch()`, and `launch()` loops forever, so `main` does not return.

The other `.cpp` files are pulled in with `#include` from `main.cpp`. One file starts the program. The classes live under `networking/`.

## What gets initialized

`testserver` constructs `Server` with:

| Argument | Value | Meaning |
| --- | --- | --- |
| domain | `AF_INET` | IPv4 |
| type | `SOCK_STREAM` | TCP |
| protocol | `0` | default for TCP |
| port | `8080` | listen port |
| interface | `INADDR_ANY` | every local address |
| backlog | `10` | queued connections waiting for `accept` |

Construction then walks down the classes. Each one finishes its own step before the next starts:

1. `Socket` fills `sockaddr_in` (`sin_family`, `htons(port)`, `htonl(interface)`) and calls `socket()`. If the fd is negative, `test_connection` prints the error and exits.
2. `Bind` calls `bind()` on that socket.
3. `Listener` calls `listen()` with backlog 10.
4. `Server` keeps the `Listener*`.
5. `testserver::launch()` starts the loop.

For every client the loop is the same three calls:

1. `accepter` — `accept`, then `read` into `buffer` (30000 bytes).
2. `handler` — `decide(buffer)` returns a `Reply`. `pending_status`, `pending_type`, and `pending_body` hold that reply until the next step.
3. `responder` — `http_response` builds the HTTP text, `write` sends it, `close` drops the client socket.

## OOP

Everything is in the namespace `HTTPLIB`. The socket side and the HTTP side are separate trees.

`Socket` owns the fd and the address. `network_connect` is pure virtual, so nothing can construct a bare `Socket`. Two subclasses fill that method:

- `Bind` implements it as `bind()`. Server side.
- `Connect` implements it as `connect()`. Client side. The running server never constructs it. It exists so a client uses the same base class as the server.

`Listener` is a `Bind` that also calls `listen()`.

`Server` holds the `Listener`. `accepter`, `handler`, `responder`, and `launch` are pure virtual. `testserver` is the class that implements them. It also owns the request buffer and the three pending reply fields.

`Reply` is a small struct on `Server`: status line, content type, body. `decide` fills it from the raw request.

Three free functions sit next to that, not as classes:

- `take_body` keeps the bytes after the blank line `\r\n\r\n` and cuts them to `Content-Length`.
- `value_of` reads one JSON field. A quoted value is a string. Anything else is read up to `,` or `}`.
- `http_response` glues status, `Content-Type`, `Content-Length`, `Connection: close`, a blank line, and the body.

```mermaid
classDiagram
  class Socket {
    socket()
    network_connect()*
  }
  class Bind {
    bind()
  }
  class Connect {
    connect()
  }
  class Listener {
    listen()
  }
  class Server {
    decide()
    accepter()*
    handler()*
    responder()*
    launch()*
  }
  class testserver {
    buffer
    pending reply
  }
  Socket <|-- Bind
  Socket <|-- Connect
  Bind <|-- Listener
  Server o-- Listener
  Server <|-- testserver
```

## Routes

`decide` reads the first line only: `METHOD path HTTP/1.1`.

- `GET` — plain text, `GET Route from server`
- `POST` and path `/users` — `take_body`, then `value_of` for `name` and `year`, reply is JSON
- anything else — `404 Not Found`

## What this server has

A single `main` that calls `socket`, `bind`, `listen`, `accept`, `read`, and `write` in one function does not have this split. This program does.

```mermaid
flowchart LR
  subgraph plain [One function]
    p1[socket] --> p2[bind] --> p3[listen] --> p4[accept read write]
  end
  subgraph here [This server]
    s[Socket] --> b[Bind] --> l[Listener]
    l --> srv[Server]
    srv --> ts[testserver]
    ts --> acc[accepter]
    acc --> han[handler and decide]
    han --> res[responder]
  end
```

| | One `main` with socket calls | This server |
| --- | --- | --- |
| Create the fd | inline `socket()` | `Socket` |
| Attach it | inline `bind()` | `Bind`, and `Connect` for a client |
| Wait for clients | inline `listen()` | `Listener` |
| One request | one block of code | `accepter`, `handler`, `responder` |
| Which reply | fixed string | `decide` by method and path |
| POST JSON | not parsed | `take_body` and `value_of` |
| Bytes on the wire | one handwritten string | `Reply` plus `http_response` |

One client is served at a time. The loop blocks on `accept` and `read`. There is no TLS, no keep-alive, and no file serving. `Connection: close` ends each response.
