# Logs

System, kernel, service, and desktop log viewer for the [Freesbee](https://github.com/freesbee-desktop/freesbee) desktop on FreeBSD.

![Logs screenshot](docs/screenshots/logs.png)

## Features

- **Sources:** the system log (`/var/log/messages`), the kernel's messages
  (`dmesg`), the current Freesbee session (`~/.local/state/freesbee/session.log`),
  logins and security (`/var/log/auth.log`, `/var/log/security`) and services
  (`/var/log/daemon.log`, `/var/log/cron`). Files only root can read show a
  note instead; Logs never asks for root.
- **Important:** errors and warnings from every source together, newest
  first. Search with `Ctrl+F`, and filter by **Errors**, **Warnings** or
  **Info**.
- **Live:** rereads the logs every 2 seconds, in the background, without
  moving the list or losing the selected entry.
- **Details and export:** the full line of the selected entry with **Copy
  Entry**, export of what the filter shows (`Ctrl+E`), and any local log file
  with `Ctrl+O` or by dropping it on the window.
- **Limits:** reads the last 4 MiB (at most 5,000 lines) of each file, and
  removes terminal escape codes and text direction controls before showing a
  line.
- Follows the light and dark themes, speaks Brazilian Portuguese, and opens
  its Help with `F1`.

## Building

### FreeBSD 15

```sh
pkg install cmake ninja git pkgconf qt6-base qt6-declarative qt6-tools
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

To build against local checkouts of Freesbee and Mahina:

```sh
cmake -B build -G Ninja \
  -DFETCHCONTENT_SOURCE_DIR_FREESBEE=/path/to/freesbee \
  -DFETCHCONTENT_SOURCE_DIR_MAHINA=/path/to/mahina
cmake --build build
```

## Usage

```sh
./build/freesbee-logs                                # Inspect local system logs
./build/freesbee-logs /path/to/app.log               # Open a specific local log file
./build/freesbee-logs --demo --dark                  # Offline sample FreeBSD + Freesbee logs
./build/freesbee-logs --demo --category important    # Jump straight to Important (errors/warnings)
./build/freesbee-logs --demo-restricted --category auth # Preview restricted 0600 auth.log view
```

## Shortcuts

- `Ctrl+1`–`Ctrl+6` — Switch category (Important, System, Kernel, Desktop, Security & Auth, Services)
- `Ctrl+F` — Search messages, services, or PIDs
- `Ctrl+O` — Open local log file
- `Ctrl+E` — Export filtered logs
- `Ctrl+R` / `F5` — Refresh
- `F1` — Open Help
- `Ctrl+Q` — Quit

## Changelog

See [CHANGELOG.md](CHANGELOG.md).

## Security

> [!IMPORTANT]
> Please do not report security problems in public issues: email
> security@freesbee.dev instead. See [SECURITY.md](SECURITY.md).

## License

BSD-2-Clause. See [LICENSE](LICENSE).
