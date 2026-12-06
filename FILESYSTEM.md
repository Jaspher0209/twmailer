# Filesystem Overview

This document describes the purpose of every meaningful repository entry in `twmailer`.

## Repository tree

```text
.
├── .vscode/
│   ├── c_cpp_properties.json
│   ├── launch.json
│   ├── settings.json
│   └── tasks.json
├── mails/
│   ├── Haru_spool.txt
│   ├── Jaspher_spool.txt
│   └── fg_spool.txt
├── Makefile
├── clientSocket.cpp
├── clientSocket.hpp
├── ldap_auth.cpp
├── ldap_auth.hpp
├── mail_delete.hpp
├── mail_list.hpp
├── mail_send.hpp
├── mail_spoolAppender.hpp
├── mail_spoolReader.hpp
├── mypw.cpp
├── mypw.h
├── serverSocket.cpp
├── serverSocket.hpp
├── todo
├── twmailer-client
├── twmailer-server
├── twmailerClient.cpp
└── twmailerServer.cpp
```

## Executable entry points

### `twmailerServer.cpp`

Creates and runs the server process.

Responsibilities:

- Requires `<port>` and `<spoolDirectory>` arguments.
- Creates the spool directory if it does not exist.
- Starts `ServerSocket` and enters the accept loop.
- Calls `fork()` for every accepted connection.
- Keeps per-child login state in `isAuthenticated`, `currentUser`, and `loginAttempts`.
- Dispatches `LOGIN`, `SEND`, `LIST`, `READ`, `DELETE`, and `QUIT` commands.
- Uses `SIGCHLD` handling to reap finished child processes.
- Closes an unexpected-disconnected client and lets the parent accept new clients.

### `twmailerClient.cpp`

Creates and runs the interactive client process.

Responsibilities:

- Reads server IP address and port from command-line arguments.
- Opens a `ClientSocket` connection.
- Keeps `loggedIn` and `currentUser` state.
- Displays a `[Client]:` prompt.
- Sends commands and exchanges command-specific data with the server.
- Collects credentials and mail fields.
- Prints subjects or message content returned by the server.

## Server-side socket layer

### `serverSocket.hpp`

Declares `ServerSocket`:

- Owns a listening socket file descriptor.
- Stores the port and `sockaddr_in` address.
- Exposes constructor/destructor, bind, listen, accept, and descriptor operations.

### `serverSocket.cpp`

Implements the server socket.

- Creates an IPv4 stream socket.
- Sets `127.0.0.1` as the server address.
- Converts the port with `htons()`.
- Implements `bind()`, `listen()`, and `accept()`.
- Closes the descriptor in the destructor.

## Client-side socket layer

### `clientSocket.hpp`

Declares `ClientSocket`:

- Owns a connected socket file descriptor.
- Stores the server port and `sockaddr_in` address.
- Exposes connection and descriptor operations.

### `clientSocket.cpp`

Implements the client socket.

- Creates an IPv4 stream socket.
- Converts the requested port to network byte order.
- Uses `inet_aton()` to validate and assign the server IP.
- Calls `connect()` to establish the TCP session.

## Authentication layer

### `ldap_auth.hpp`

Declares `ldapAuthenticate(username, password)`, which returns whether LDAP simple bind succeeds.

### `ldap_auth.cpp`

Implements LDAP authentication.

- Calls `ldap_initialize()` with `ldap://ldap.technikum-wien.at:389`.
- Requests LDAP protocol version 3.
- Starts TLS using `ldap_start_tls_s()`.
- Builds `uid=<username>,ou=people,dc=technikum-wien,dc=at`.
- Calls `ldap_sasl_bind_s()` with the password as a simple bind credential.
- Returns `true` only when binding succeeds and always performs `ldap_unbind_ext_s()`.

## Mail composition and validation

### `mail_send.hpp`

Defines the `Mail` structure:

```cpp
struct Mail {
    string sender;
    string recipient;
    string subject;
    string body;
};
```

It also provides:

- `sendMail(currentUser)` — prompts for recipient, subject, and body, ends body input on `.`, and formats the plain-text mail.
- `validateMailData()` — rejects usernames over eight characters and subjects over eighty characters according to the project’s basic validation rules.

The formatted mail is:

```text
FROM: sender
TO: recipient
SUBJECT: subject
-MESSAGE-
body
```

## Mail spool storage

### `mail_spoolAppender.hpp`

Defines `MailAppender`.

- `saveMailToFile()` extracts the `TO:` recipient and appends formatted mail to `<recipient>_spool.txt`.
- Writes `mailData + "---\n"` as a complete mailbox record.
- `updateSpoolFile()` rewrites a spool path after deletion, replacing all remaining complete mail blocks.

### `mail_spoolReader.hpp`

Defines `MailReader`.

- `list()` opens a spool file and extracts all `SUBJECT:` values.
- `readMailContent()` collects text after `-MESSAGE-` and before `---` for each message.
- `getMessages()` collects complete text blocks ending at `---` for deletion operations.

### `mail_list.hpp`

Transfers `std::vector<std::string>` values across sockets.

- `sendVector()` sends the item count, followed by each string length and bytes.
- `recvVector()` receives those values and rebuilds a vector on the client.

### `mail_delete.hpp`

Defines `updateMessagesInSpool()`.

- Checks that the index and message vector are valid.
- Erases the selected mail block.
- Calls `MailAppender::updateSpoolFile()` to persist the remaining messages.

## Password input

### `mypw.h`

Declares `getpass()` for terminal password entry.

### `mypw.cpp`

Implements password input.

- `getch()` temporarily disables canonical mode and terminal echo using `termios`.
- `getpass()` reads individual characters until newline.
- Supports backspace and restores terminal settings after input.

## Spool directory

### `mails/`

Contains example recipient spool files:

- `Haru_spool.txt`
- `Jaspher_spool.txt`
- `fg_spool.txt`

A production/runtime invocation can use a different directory. `twmailerServer.cpp` creates that directory if missing. A new mailbox is represented by a file at:

```text
<spool-directory>/<recipient>_spool.txt
```

The server currently searches and writes paths using the configured directory plus the recipient name.

## Build and binaries

### `Makefile`

Build definitions:

```make
all: twmailerServer twmailerClient

```

- `twmailerClient` compiles `twmailerClient.cpp`, `clientSocket.cpp`, and `mypw.cpp` into `twmailer-client`.
- `twmailerServer` compiles `twmailerServer.cpp`, `serverSocket.cpp`, and `ldap_auth.cpp` into `twmailer-server`.
- The server target adds `-lldap -llber`.
- `clean` removes both executables.

### `twmailer-server`

Prebuilt Linux server executable committed to the repository.

### `twmailer-client`

Prebuilt Linux client executable committed to the repository.

These binaries may be stale relative to source. Rebuilding with `make` is recommended.

## Editor configuration

### `.vscode/`

Contains local Visual Studio Code settings:

- `c_cpp_properties.json` — C/C++ IntelliSense and compiler include configuration.
- `launch.json` — local executable launch configuration.
- `settings.json` — workspace C/C++ settings.
- `tasks.json` — build task configuration.

## Project notes

### `todo`

Contains historical TODO and implementation notes, including:

- Planned socket and string learning tasks.
- Completed socket, client/server argument, SEND, QUIT, LIST, and READ work.
- Notes for possible refactoring.
- Date and status information for the project.

## Runtime interaction map

```text
twmailerClient.cpp
        │
        ├── ClientSocket ── TCP ── ServerSocket
        ├── mypw.cpp                    │
        ├── sendMail()                  ├── fork() per client
        └── recvVector()                 ├── ldap_auth.cpp
                                        ├── validateMailData()
                                        ├── MailReader
                                        ├── MailAppender
                                        └── mail_delete.hpp
                                                   │
                                                   ▼
                                            <recipient>_spool.txt
```

## Key module boundaries

| Module | Boundary responsibility | Collaborators |
| --- | --- | --- |
| `twmailerServer.cpp` | Server startup and command dispatch | Sockets, LDAP, mail modules |
| `twmailerClient.cpp` | User interaction and client state | Sockets, mail sender, vector transfer |
| `ServerSocket` | Listening TCP transport | OS socket API |
| `ClientSocket` | Outbound TCP transport | OS socket API |
| `ldap_auth` | Identity verification | OpenLDAP and LDAP server |
| `MailAppender` | Mail persistence | `mail_send`, spool files |
| `MailReader` | Mail parsing | Spool files |
| `mail_list` | Vector transport | TCP socket |
| `mail_delete` | Spool deletion logic | `MailReader`, `MailAppender` |
| `mypw` | Private terminal input | POSIX terminal API |
