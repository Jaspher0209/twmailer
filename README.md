# twmailer

**twmailer** is a C++ client/server mail exercise that demonstrates TCP socket programming, LDAP authentication, process concurrency, and file-based message storage.

The project consists of an interactive terminal client and a server that accepts multiple connections. Each client is handled by a forked child process, while mail is persisted in plain-text `<recipient>_spool.txt` files.

## Features

- Interactive terminal mail client
- IPv4/TCP communication with a local server
- LDAP authentication with three-attempt login limit
- Concurrent client handling through `fork()`
- Send, list, read, and delete operations
- Recipient-specific plain-text spool files
- Hidden terminal password entry
- Make-based C++ build

## Stack

- **Primary language:** C++ (99.3%)
- **Build language:** Makefile (0.7%)
- **Networking:** POSIX sockets (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`)
- **Concurrency:** `fork()` and `SIGCHLD` child-process cleanup
- **Authentication:** OpenLDAP
- **Storage:** Plain-text files in a configurable spool directory

## Architecture

```text
┌──────────────────────────────┐       TCP/IPv4       ┌──────────────────────────────┐
│       twmailer-client        │ <------------------> │       twmailer-server        │
│                              │                      │                              │
│ twmailerClient.cpp          │      commands        │ twmailerServer.cpp           │
│ ClientSocket                │  LOGIN / SEND /      │ accept() + fork() child       │
│ mail_send / mail_list       │  LIST / READ /       │ serverSocket.cpp              │
│ mypw password input         │  DELETE / QUIT       │                              │
└──────────────┬───────────────┘                      └──────────────┬───────────────┘
               │                                                     │
               │                                                     ├── ldap_auth.cpp
               │                                                     │   LDAP TLS bind
               │                                                     │
               │                                                     ├── mail_send.hpp
               │                                                     ├── mail_spoolAppender.hpp
               │                                                     ├── mail_spoolReader.hpp
               │                                                     ├── mail_list.hpp
               │                                                     └── mail_delete.hpp
               │                                                     │
               │                                                     ▼
               │                                         ┌──────────────────────────┐
               └────────────────────────────────────────►│  <spool-directory>/      │
                                                         │  <recipient>_spool.txt   │
                                                         └──────────────────────────┘
```

### How the building blocks work together

1. **Startup and networking**
   - `twmailerServer.cpp` creates a `ServerSocket`, binds to port `127.0.0.1:<port>`, and listens.
   - `twmailerClient.cpp` creates a `ClientSocket` and connects using `<server-ip> <port>`.

2. **Command session**
   - The client reads commands from the terminal and sends them to the server.
   - The server receives commands in a loop in a dedicated child process.
   - Every new TCP connection gets its own forked child, and the parent continues accepting connections.

3. **Authentication**
   - `LOGIN` sends the username and password to the server.
   - `ldap_auth.cpp` starts LDAP v3 with TLS and binds to `ldap.technikum-wien.at:389`.
   - The server tracks authentication and login attempts per client process. After three failures it closes the connection.

4. **Message sending**
   - `mail_send.hpp` collects the recipient, subject, and body.
   - The client sends a formatted mail beginning with `FROM:`, `TO:`, `SUBJECT:`, and `-MESSAGE-`.
   - The server validates it and `MailAppender` extracts the `TO:` value and appends the message to `<recipient>_spool.txt`.

5. **Listing and reading**
   - `LIST` asks for a mailbox username and uses `MailReader::list()` to extract subjects.
   - `mail_list.hpp` sends the subject vector across the socket by first sending its size and then each length/value pair.
   - `READ` asks for a mailbox username and a one-based message number, then `MailReader::readMailContent()` returns the selected message body.

6. **Deletion**
   - `DELETE` asks for a mailbox and message number.
   - `MailReader::getMessages()` reads complete mail blocks.
   - `updateMessagesInSpool()` removes the selected block and `MailAppender::updateSpoolFile()` rewrites the spool file.

7. **Terminal password handling**
   - `mypw.cpp` changes terminal flags to disable echo, reads password characters one at a time, and restores the original terminal settings.

## Protocol commands

| Command | Result |
| --- | --- |
| `LOGIN` | Authenticates the client with LDAP |
| `SEND` | Collects and stores a new message |
| `LIST` | Returns message subjects for a recipient |
| `READ` | Returns message body by mailbox and number |
| `DELETE` | Removes message by mailbox and number |
| `QUIT` | Ends the client session |

Authentication is required before `SEND`, `LIST`, `READ`, and `DELETE`. The server and client use plain `send()`/`recv()` calls without an application-level framing layer.

## Mail spool format

Mail is stored in:

```text
<spool-directory>/<recipient>_spool.txt
```

Each message is written as:

```text
FROM: sender
TO: recipient
SUBJECT: subject
-MESSAGE-
Message body
---
```

The `---` line separates messages. The repository includes example spool files in `mails/`.

## Build and run

### Requirements

- Linux environment
- `g++`
- `make`
- OpenLDAP development libraries
- Access to the configured LDAP server

Ubuntu/Debian example:

```bash
sudo apt install build-essential libldap2-dev
```

### Build

```bash
git clone https://github.com/Jaspher0209/twmailer.git
cd twmailer
make
```

Build targets:

- `make` or `make twmailerServer twmailerClient` — builds both executables
- `make clean` — removes both executables

The build creates:

- `twmailer-server`
- `twmailer-client`

### Start the server

```bash
./twmailer-server <port> <spool-directory>
```

Example:

```bash
./twmailer-server 8080 mails
```

The server creates the spool directory if missing and listens on `127.0.0.1`.

### Start the client

In another terminal:

```bash
./twmailer-client <server-ip> <port>
```

Example:

```bash
./twmailer-client 127.0.0.1 8080
```

At the prompt, enter `LOGIN`, then authenticate with a valid LDAP username and password. Mail commands can then be entered as shown above.

## Repository layout

```text
.
├── twmailerServer.cpp       # Server entry point and command dispatch
├── twmailerClient.cpp       # Interactive client entry point
├── serverSocket.cpp/hpp     # TCP listening socket wrapper
├── clientSocket.cpp/hpp     # TCP client socket wrapper
├── ldap_auth.cpp/hpp        # LDAP/TLS authentication
├── mail_send.hpp            # Mail composition and validation
├── mail_spoolAppender.hpp   # Append and rewrite spool files
├── mail_spoolReader.hpp     # Subject, body, and complete-mail parsing
├── mail_list.hpp            # Socket transfer for subject vectors
├── mail_delete.hpp          # Remove a spool message
├── mypw.cpp/h             # Terminal password input
├── mails/                   # Example/runtime spool directory
├── Makefile                 # Build configuration
└── .vscode/                 # Editor configuration
```

See [FILESYSTEM.md](FILESYSTEM.md) for a complete file-by-file overview.

## Current limitations

- Fixed 1024-byte receive buffers and no application-level message framing
- Local loopback binding in `serverSocket.cpp`
- Plain-text spool storage without database, locking, or encryption
- Basic field validation rather than a complete mail protocol
- External LDAP availability is required for authentication
- Compiled binaries are committed alongside source files

## License

No license is currently specified.
