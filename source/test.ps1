# SPDX-FileCopyrightText: 2026 Better Radio contributors
# SPDX-License-Identifier: AGPL-3.0-only
#Requires -Version 7.0
$ErrorActionPreference = 'Stop'
if (-not $IsWindows) { throw 'The production path matcher uses Windows path semantics.' }
if ('RadioEvidenceChecks' -as [type]) { throw 'Use a new pwsh process for each run.' }
$files = @('src/LoaderEvidence45.cs','src/ListenerEvidence45.cs','tests/EvidenceChecks.cs') |
    ForEach-Object { Join-Path $PSScriptRoot $_ }
Add-Type -LiteralPath $files -CompilerOptions '/warnaserror+'
[RadioEvidenceChecks]::Run()
