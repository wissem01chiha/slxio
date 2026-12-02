
# Copyright 2025-2026 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License"); you may not
# use this file except in compliance with the License. You may obtain a copy of
# the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
# WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
# License for the specific language governing permissions and limitations under
# the License.

$repositoryRoot = Split-Path -Parent $PSScriptRoot
$updaterPath = Join-Path $repositoryRoot 'tools\utils\git\update-common.py'

if (-not (Test-Path -LiteralPath $updaterPath -PathType Leaf)) {
    throw "python updater not found: $updaterPath"
}

$manifestPaths = @(
    Get-ChildItem -LiteralPath $PSScriptRoot -Directory |
        ForEach-Object {
            $manifestPath = Join-Path $_.FullName 'update.json'
            if (Test-Path -LiteralPath $manifestPath -PathType Leaf) {
                $manifestPath
            }
        } |
        Sort-Object
)

if ($manifestPaths.Count -eq 0) {
    Write-Host "no update.json manifests found under '$PSScriptRoot'."
    return
}

foreach ($manifestPath in $manifestPaths) {
    Write-Host "`nUpdating $manifestPath"
    & python $updaterPath $manifestPath
    if ($LASTEXITCODE -ne 0) {
        throw "Update failed for '$manifestPath' (exit code $LASTEXITCODE)."
    }
}

Write-Host "`nUpdated $($manifestPaths.Count) packages."
