$ErrorActionPreference = "Stop"

$maxIterations = 200
$statusPath = ".\.claude-runner\status.json"

for ($i = 1; $i -le $maxIterations; $i++) {
    Write-Host ""
    Write-Host "=== Claude iteration $i of $maxIterations ==="

    .\once.ps1

    if (-not (Test-Path $statusPath)) {
        Write-Warning "Claude did not create $statusPath. Stopping to avoid an infinite loop."
        exit 1
    }

    $status = Get-Content $statusPath -Raw | ConvertFrom-Json

    Write-Host "Status: $($status.reason)"

    if ($status.done -eq $true) {
        Write-Host "All PRD tasks are complete."
        exit 0
    }
}

Write-Warning "Reached max iteration limit of $maxIterations before completion."
exit 1