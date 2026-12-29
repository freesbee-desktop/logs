# Changelog

## Unreleased

- Build: built as C++20 (C++17 before), the standard Freesbee and its apps
  follow.

## 0.45.0

- New: first public release of Logs (`freesbee-logs`), a log viewer for
  FreeBSD that never asks for root:
  - **Sources:** `/var/log/messages`, `dmesg` (or `/var/run/dmesg.boot`), the
    Freesbee session log, `auth.log` and `security` when readable, and
    `daemon.log` and `cron`. A file only root can read shows a note.
  - **Important:** errors and warnings from every source, newest first, with
    search and severity filters.
  - **Live:** rereads every 2 seconds in the background, keeping the list's
    place and the selected entry.
  - **Files:** open any local log file (argument, `Ctrl+O` or drag and drop)
    and export the filtered entries (`Ctrl+E`, `0600`).
  - **Demo and translation:** `--demo` and `--demo-restricted`, Brazilian
    Portuguese, `F1` Help, and unit tests.
