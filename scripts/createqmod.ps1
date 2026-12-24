#!/usr/bin/env pwsh
# QPM2 creates a fresh archive on every invocation. Keep -Clean for existing callers.
param([string]$QmodName = 'MultiplayerExtensions', [switch]$Clean)

$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Split-Path -Parent $PSScriptRoot)
try {
    if ([string]::IsNullOrWhiteSpace($QmodName)) { throw 'A QMOD name is required' }
    if (!$QmodName.EndsWith('.qmod')) { $QmodName += '.qmod' }
    & qpm2 qmod zip --skip_build --offline $QmodName
    exit $LASTEXITCODE
}
finally { Pop-Location }
