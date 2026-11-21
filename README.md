<!--
SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
SPDX-License-Identifier: CC0-1.0
-->

# kde-workspace-mcp

MCP server for the KDE workspace.

## Build

```bash
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

## Pre-commit

Configuring the project installs the git hook automatically when
`prek` or `pre-commit` is available. To run all hooks manually:

```bash
prek run --all-files
```
