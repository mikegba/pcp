# src

## Overview

Implements the Performance Metrics Collection Daemon (`pmcd`), accepting client network and Unix socket connections, enforcing host/user/group access controls, managing DSO/pipe/socket PMDAs, and multiplexing PMAPI PDUs between clients and domain agents.

## Interface

- `[pmcd.c:main]` — Entry point for the `pmcd` daemon; CLI flags: `-A`, `-C`/`--maxctx`, `-c`/`--config`, `-D`/`--debug`, `-f`/`--foreground`, `-F`/`--managed`, `-H`/`--hostname`, `-i`/`--interface`, `-l`/`--log`, `-L`/`--maxbytes`, `-M`/`--maxmetric`, `-N`/`--uniqnames`, `-n`/`--namespace`, `-p`/`--port`, `-q`, `-Q`/`--remotecert`, `-s`/`--socket`, `-S`/`--reqauth`, `-t`, `-T`/`--trace`, `-U`/`--username`, `-v`/`--verify`, `-x`, `-?`/`--help`
- `[pmcd.c:HandleClientInput]` — Reads incoming PDUs from ready client sockets and dispatches handlers for `PDU_PROFILE`, `PDU_FETCH`, `PDU_HIGHRES_FETCH`, `PDU_INSTANCE_REQ`, `PDU_LABEL_REQ`, `PDU_DESC_REQ`, `PDU_DESC_IDS`, `PDU_TEXT_REQ`, `PDU_RESULT`, `PDU_PMNS_IDS`, `PDU_PMNS_NAMES`, `PDU_PMNS_CHILD`, `PDU_PMNS_TRAVERSE`, and `PDU_CREDS`
- `[pmcd.c:Shutdown]` — Orderly daemon shutdown closing PMDA connections, harvesting child processes, closing client sockets, request ports, and TLS state
- `[pmcd.c:TerminateAgent]` — Terminates a running pipe/socket PMDA via `pmdaRootProcessTerminate` or `__pmProcessTerminate`
- `[pmcd.c:CleanupClient]` — Cleans up disconnected or rejected client state, decrements ACL counts, and clears agent profile references
- `[client.h:ClientInfo]` — Per-client connection structure tracking `fd`, status flags, context profiles hash table, `denyOps` bitmask, `pduInfo`, `seq`, start time, network address, and connection attributes
- `[client.c:AcceptNewClient]` — Accepts a new client connection on a request socket and initializes its `ClientInfo` slot
- `[client.c:NewClient]` — Allocates or reuses a `ClientInfo` slot in the client array and relocates agent `profClient` pointers if `realloc` moves the table
- `[client.c:DeleteClient]` — Closes client socket, frees profile and attribute hashes, clears DSO PMDA borrowed profile pointers, and notifies PMDAs of context end
- `[client.c:ClearAgentProfile]` — Clears an agent's cached client profile reference and resets DSO PMDA `e_prof` pointer before profile deallocation
- `[client.c:MarkStateChanges]` — Broadcasts `PMCD_*` state change flags to all connected clients
- `[client.c:CheckClientAccess]` — Checks host-level access control via `__pmAccAddClient`
- `[client.c:CheckAccountAccess]` — Checks user/group-level access control via `__pmAccAddAccount` and enforces `PM_SERVER_FEATURE_CREDS_REQD`
- `[pmcd.h:AgentInfo]` — Per-agent structure tracking `pmDomainId`, `ipcType` (`AGENT_DSO`, `AGENT_SOCKET`, `AGENT_PIPE`), `pduVersion`, `inFd`/`outFd`, `profClient`/`profIndex`, status bitfields, termination reason, and `DsoInfo`/`SocketInfo`/`PipeInfo` union
- `[agent.c:CleanupAgent]` — Closes agent descriptors/DSO handle, unlinks `AF_UNIX` socket, reaps child process via `waitpid` or `pmdaroot`, records exit/signal reason, and marks `PMCD_DROP_AGENT`
- `[config.c:ParseInitAgents]` — Parses `pmcd.conf` and `pmcd.conf.access`, initializes access control lists, starts/connects configured PMDAs, and populates `mapdom[]`
- `[config.c:ParseRestartAgents]` — Reconciles running agents against updated `pmcd.conf`/`pmcd.conf.access` on `SIGHUP` or auto-restart, restarting deceased or newly configured agents and re-evaluating client ACLs
- `[dofetch.c:DoFetch]` — Handles `PDU_FETCH` requests by splitting PMIDs by domain, dispatching to DSO/daemon PMDAs, multiplexing responses, and sending `PDU_RESULT`
- `[dofetch.c:DoHighResFetch]` — Handles `PDU_HIGHRES_FETCH` requests and returns high-resolution timestamped results via `__pmSendHighResResult`
- `[dostore.c:DoStore]` — Handles `PDU_RESULT` store requests by splitting `pmValueSet`s by domain, invoking DSO store callbacks or forwarding `PDU_RESULT` to daemon PMDAs, and returning `PDU_ERROR` status
- `[dopdus.c:DoCreds]` — Handles `PDU_CREDS` for client version negotiation, TLS/SASL handshake, container attributes, and account access verification

## Invariants

- `[pmcd.h:MAXDOMID]` — Domain IDs are restricted to `0..510` (9 bits, with `511` reserved for `DYNAMIC_PMID`); enforced in `[config.c:ReadConfigFiles]`
- `[pmcd.c:HandleClientInput]` — Clients with unknown IPC version (`UNKNOWN_VERSION`) must send `PDU_CREDS` as their first PDU or be disconnected with `PM_ERR_IPC`
- `[pmcd.c:HandleClientInput]` — Client operations are gated by `cp->denyOps` bitmask (`PMCD_OP_FETCH` for queries/fetches/profiles, `PMCD_OP_STORE` for `DoStore`), returning `PM_ERR_PERMISSION` when denied
- `[dofetch.c:HandleFetch]` — A valid client context profile (`ctxnum >= 0` and registered via `DoProfile`) must exist before `DoFetch`/`DoHighResFetch` is permitted, otherwise `PM_ERR_NOPROFILE` is returned
- `[dofetch.c:HandleFetch]` — Fetch requests with `nPmids > maxmetrics` are rejected with `PM_ERR_TOOBIG`
- `[dopdus.c:DoProfile]` — Client context slot index `ctxnum` must be `< maxctx`, otherwise `-EAGAIN` is returned
- `[dofetch.c:ExtractState]` — PMDAs may only set state change bits within `0x3f` and may not set `PMCD_AGENT_CHANGE` or `PMCD_HOSTNAME_CHANGE`; invalid flags are masked to `PMCD_LABEL_CHANGE | PMCD_NAMES_CHANGE`
- `[client.c:RelocateClientRefs]` — Whenever the `client[]` array is reallocated in `NewClient`, all `agent[i].profClient` pointers into the old array are relocated to prevent dangling profile pointers
- `[client.c:ClearAgentProfile]` — Before freeing or replacing a client's `pmProfile`, any DSO PMDA holding a borrowed pointer in `dp->version.any.ext->e_prof` has that pointer cleared to `NULL`
- `[dopdus.c:DoCreds]` — When `PM_SERVER_FEATURE_CERT_REQD` (`-Q`) is enabled, non-loopback and non-Unix-socket clients must negotiate `PDU_FLAG_SECURE` or fail with `PM_ERR_NEEDCLIENTCERT`
- `[config.c:ReadConfigFiles]` — Duplicate `pmDomainId` assignments across agents in `pmcd.conf` are rejected, and at least one PMDA must be configured (`[pmcd.c:main]`)

## Side Effects

- `[pmcd.c:main]` — Reads environment variables `PMCD_PORT`, `PMCD_LOCAL`, `PMCD_MAXPENDING`, `PMCD_CREDS_TIMEOUT`, and `PMCD_RESTART_AGENTS` (`[pmcd.c:ClientLoop]`), sets `umask(022)`, daemonizes or notifies service manager, writes PID file, drops privileges via `pmSetProcessIdentity`, opens log file, and binds listening sockets
- `[pmcd.c:main]` — Installs signal handlers for `SIGINT`, `SIGTERM` (`[pmcd.c:SigIntProc]`), `SIGHUP` (`[pmcd.c:SigHupProc]`), `SIGBUS`, and `SIGSEGV` (`[pmcd.c:SigBad]`)
- `[config.c:ContactAgents]` — Loads DSO PMDAs via `dlopen`/`dlsym` (`[config.c:GetAgentDso]`), spawns pipe/socket child PMDAs via `pmdaroot` (`[config.c:CreateRootAgentPOSIX]`), `fork`/`execvp` (`[config.c:CreateAgentPOSIX]`), or `__pmProcessCreate` (`[config.c:CreateAgentWin32]`), and connects to agent sockets (`[config.c:ConnectSocketAgent]`)
- `[agent.c:CleanupAgent]` — Closes agent file descriptors/sockets, unlinks `AF_UNIX` socket files, calls `dlclose` on DSO handles, and reaps child processes
- `[pmcd.c:Shutdown]` — Sends termination requests to child PMDAs via `pmdaroot` or `SIGKILL` (`__pmProcessTerminate`), closes all client and server sockets, and shuts down TLS state

## Verification

- Run: `cd qa && ./check`
