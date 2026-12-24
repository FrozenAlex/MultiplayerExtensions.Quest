#!/usr/bin/env pwsh
param(
    [Alias('rebuild')][switch]$Clean,
    [switch]$Offline
)

$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Split-Path -Parent $PSScriptRoot)
try {
    $restore = @('restore')
    if ($Offline) { $restore += '--offline' }
    & qpm2 @restore
    if ($LASTEXITCODE) { exit $LASTEXITCODE }

    $configure = @('-G', 'Ninja', '-S', '.', '-B', 'build')
    $configure += '-DCMAKE_BUILD_TYPE=Release'
    & cmake @configure
    if ($LASTEXITCODE) { exit $LASTEXITCODE }

    $build = @('--build', 'build', '--parallel', '6')
    if ($Clean) { $build += '--clean-first' }
    & cmake @build
    exit $LASTEXITCODE
}
finally { Pop-Location }
