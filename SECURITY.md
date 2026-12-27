# Security

## Reporting a problem

Please do not report security problems in public issues or pull requests.
Write to **security@freesbee.dev** instead, with what you found, how to
reproduce it, and the Logs version or commit. You will get an answer within
a week. Once a fix is out, the problem is described in the release notes, with
credit to you if you want it.

Freesbee is a one-person project for now: there is no bug bounty.

## Supported versions

Only the latest release, and the `main` branch, get security fixes.

## Threat model and boundaries

Log files frequently contain untrusted input from remote clients, network
packets, and third-party services. `freesbee-logs` runs strictly as an
unprivileged user process with no privilege escalation, no network access,
and no shell execution.

- **No privilege escalation:** `freesbee-logs` only reads log files the
  current user is already permitted to read. Restricted files such as
  `/var/log/auth.log` (`0600 root:wheel`) display an explanatory notice
  instead of requesting root access.
- **No shell invocation:** on FreeBSD, kernel logs are read by invoking
  `/sbin/dmesg` directly via `QProcess` with a strict timeout and a 4 MiB
  output cap.
- **Bounded reads and symlink refusal:** file inspection reads at most the
  trailing 4 MiB (up to 5,000 lines per source) so multi-gigabyte logs cannot
  exhaust memory, and refuses symbolic links for both reading and exporting.
- **Plain-text rendering and escape stripping:** ANSI terminal escape
  sequences, control bytes, and Unicode bidirectional override/isolate
  characters are stripped before display, and every log entry is rendered
  exclusively with `Text.PlainText`.
- **Safe atomic exports:** **Export** writes via `QSaveFile` with `0600`
  owner-only permissions and refuses to overwrite symbolic links or
  directories.
- **External links:** the About dialog opens links strictly over `https://`
  with a non-empty host, no embedded credentials, and no control characters.
