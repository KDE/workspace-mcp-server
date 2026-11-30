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

Tools are grouped by category. Tools marked "read-only" never change the
workspace; the others ask for confirmation (see below).

### Virtual desktops (KWin)

- `virtual_desktop_get_count` (read-only): return the number of virtual
  desktops, their names and the current one.
- `virtual_desktop_set_count` (destructive): change the number of virtual
  desktops (`count`, from 1 to 25). Desktops are added or removed at the
  end; windows on removed desktops are moved to the remaining ones.
- `virtual_desktop_switch`: make a virtual desktop the current one
  (`desktop`, numbered from 1 as listed by `virtual_desktop_get_count`).
- `virtual_desktop_next` / `virtual_desktop_previous`: switch to the next or
  previous virtual desktop (wraps around if enabled in KWin).
- `virtual_desktop_set_name`: rename a virtual desktop (`desktop`, numbered
  from 1, and `name`, at most 100 characters).
- `virtual_desktop_create`: create a virtual desktop (optional `name` and
  `position`, numbered from 1; by default it is added after the last one).
- `virtual_desktop_remove` (destructive): remove a virtual desktop
  (`desktop`, numbered from 1). Windows on it are moved to the remaining
  desktops; the last desktop cannot be removed.

### Activities

- `activities_list` (read-only): return the activities with their ids,
  names, descriptions, states and the current one.
- `activities_switch`: make an activity the current one (`activity`, id or
  name).
- `activities_next` / `activities_previous`: switch to the next or previous
  activity.
- `activities_create`: create an activity (`name`) and return its id.
- `activities_set_name`: rename an activity (`activity`, `name`).
- `activities_set_description`: set the description of an activity
  (`activity`, `description`; an empty string clears it).
- `activities_remove`: remove an activity (`activity`); the last one cannot
  be removed.

### Screen saver

- `screen_saver_get_active` (read-only): return whether the screen saver is
  active.
- `screen_saver_set_active`: activate the screen saver, which locks the
  screen (`active`; deactivation is not supported).
- `screen_saver_lock_screen`: lock the screen of the current session.

### Window manager

- `show_desktop`: show the desktop by minimizing all windows, or restore
  them (`show`).

### Plasma appearance

- `plasma_color_scheme_list` (read-only) / `plasma_color_scheme_set`: list
  the installed color schemes, or apply one (`name`).
- `plasma_desktop_theme_list` (read-only) / `plasma_desktop_theme_set`:
  list the installed desktop themes, or apply one (`name`).
- `plasma_cursor_theme_list` (read-only) / `plasma_cursor_theme_set`: list
  the installed cursor themes as "Display Name [id]", or apply one (`name`,
  the id between brackets).

### Clipboard (Klipper)

- `plasma_clipboard_get_contents` (read-only): return the current text
  contents of the clipboard.
- `plasma_clipboard_set_contents`: replace the clipboard contents with
  `text`.
- `plasma_clipboard_get_history` (read-only): return the clipboard history
  as a JSON array of strings, most recent first.
- `plasma_clipboard_clear_history`: clear the whole clipboard history.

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

`kdeworkspacemcp --list-tools` prints the supported tools and exits.

Only one instance runs per session (`org.kde.kdeworkspacemcp` on D-Bus).

Debug output uses the `org.kde.kdeworkspacemcp` logging category.

## Requirements

- Linux or FreeBSD
- Qt >= 6.10 (Core, DBus, Widgets)
- KDE Frameworks >= 6.30 (I18n, CoreAddons, Config, Crash, DBusAddons,
  KCMUtils)
- KTextAddons >= 2.3.46 (TextAutoGenerateTextMcpProtocolCore and
  TextAutoGenerateTextMcpProtocolWidgets)
- At runtime, the Plasma services used by the tools: KWin (virtual
  desktops, show desktop), the activity manager (`kactivitymanagerd`), the
  screen locker, Klipper (clipboard) and the `plasma-apply-colorscheme`,
  `plasma-apply-desktoptheme` and `plasma-apply-cursortheme` commands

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
