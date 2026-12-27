# Logs

Logs inspects FreeBSD system, kernel, service, and Freesbee desktop logs without requiring root privileges.

## Categories

- **Important (`Ctrl+1`):** aggregates errors and warnings from all readable log sources.
- **System (`Ctrl+2`):** `/var/log/messages` (`syslogd`).
- **Kernel (`Ctrl+3`):** `/sbin/dmesg` and `/var/run/dmesg.boot`.
- **Desktop (`Ctrl+4`):** what the current Freesbee session printed: labwc, the shell and the apps started from it. `freesbee-session` writes it to `~/.local/state/freesbee/session.log` and keeps the previous session's as `session.log.old`.
- **Security & Auth (`Ctrl+5`):** `/var/log/auth.log` and `/var/log/security` when readable by your user.
- **Services (`Ctrl+6`):** `/var/log/daemon.log` and `/var/log/cron`.

## Searching, Live Mode, and Exporting

- Filter by severity (**All**, **Errors**, **Warnings**, **Info**) or search messages, services, and PIDs (`Ctrl+F`).
- Toggle **Live** to refresh automatically every 2 seconds.
- Click any entry to inspect the full unwrapped line in **Entry Details** and copy it with **Copy Entry**.
- Export the currently filtered view with **Export** (`Ctrl+E`), or open any local `.log` file via **File → Open Log File…** (`Ctrl+O`) or drag-and-drop.

## Keyboard Shortcuts

| Shortcut | Action |
| --- | --- |
| `Ctrl+1`–`Ctrl+6` | Switch log category |
| `Ctrl+F` | Focus search |
| `Ctrl+O` | Open local log file |
| `Ctrl+E` | Export filtered logs |
| `Ctrl+R` / `F5` | Refresh |
| `F1` | Open Help |
| `Ctrl+Q` | Quit |
