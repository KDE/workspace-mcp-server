<!--
SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
SPDX-License-Identifier: CC0-1.0
-->

# kde-workspace-mcp

[MCP](https://modelcontextprotocol.io) server for the KDE Plasma workspace.
It lets an MCP client (for example an LLM assistant) query and change the
workspace through KWin and other Plasma D-Bus services.

The server uses the Streamable HTTP transport provided by the KTextAddons
MCP protocol library.

## Tools

- `virtual_desktop_count` (read-only): return the number of virtual
  desktops, their names and the current one.
- `set_virtual_desktop_count` (destructive): change the number of virtual
  desktops (`count`, from 1 to 25). Desktops are added or removed at the
  end; windows on removed desktops are moved to the remaining ones.
- `switch_virtual_desktop`: make a virtual desktop the current one
  (`desktop`, numbered from 1 as listed by `virtual_desktop_count`).
- `set_virtual_desktop_name`: rename a virtual desktop (`desktop`, numbered
  from 1, and `name`, at most 100 characters).

## Confirmation

Tools that modify the workspace ask for confirmation through a persistent
notification showing the tool name and its arguments. The call is refused
when the user rejects or dismisses the notification, or after 60 seconds
without an answer. Only one notification is shown at a time: other calls
wait their turn. The notification event is provided by KTextAddons
(`textautogeneratetextmcpprotocol.notifyrc`).

Read-only tools never ask for confirmation. Confirmation can be disabled
with `AskModify=false` in the `[General]` group of `kdeworkspacemcprc`.

## Running

The server is started at login (autostart) when it is enabled. Enable it and
configure its URL in System Settings, module "KDE Workspace MCP Server".
Settings are stored in `kdeworkspacemcprc`; saving them in the module
reloads the running server.

It can also be started manually on a given URL, ignoring the configuration
file:

```bash
kdeworkspacemcp --url http://127.0.0.1:8080/mcp
```

Only one instance runs per session (`org.kde.kdeworkspacemcp` on D-Bus).

Debug output uses the `org.kde.kdeworkspacemcp` logging category.

## Requirements

- Linux or FreeBSD
- Qt >= 6.10 (Core, DBus, Widgets)
- KDE Frameworks >= 6.30 (I18n, CoreAddons, Config, Crash, DBusAddons,
  KCMUtils)
- KTextAddons >= 2.3.46 (TextAutoGenerateTextMcpProtocolCore and
  TextAutoGenerateTextMcpProtocolWidgets)
- KWin (for virtual desktop tools)

## Build

```bash
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

Other presets are available in `CMakePresets.json` (`release`, `asan`,
`unity`, `clazy`, …). The mold or wild linker is used when available;
pass `-DUSE_FASTER_LINKER=OFF` to disable it.

## Pre-commit

Configuring the project installs the git hook automatically when
`prek` or `pre-commit` is available. To run all hooks manually:

```bash
prek run --all-files
```
