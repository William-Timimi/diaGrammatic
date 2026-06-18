$ErrorActionPreference = "Stop"

if (-not (Test-Path ".\PRD.md")) {
    throw "Missing PRD.md"
}

if (-not (Test-Path ".\once-prompt.md")) {
    throw "Missing once-prompt.md"
}

if (-not (Test-Path ".\progress.md")) {
    New-Item -ItemType File -Path ".\progress.md" | Out-Null
}

if (-not (Test-Path ".\.claude-runner")) {
    New-Item -ItemType Directory -Path ".\.claude-runner" | Out-Null
}

$prompt = Get-Content ".\once-prompt.md" -Raw

if ([string]::IsNullOrWhiteSpace($prompt)) {
    throw "once-prompt.md is empty"
}

$allowedTools = "Read,Edit,MultiEdit,Write,Bash(git status *),Bash(git diff *),Bash(git add *),Bash(git commit *),Bash(npm test *),Bash(pytest *),Bash(cargo test *),Bash(zig build test *)"

$prompt | & claude -p `
    --permission-mode bypassPermissions `
    --allowedTools $allowedTools

if ($LASTEXITCODE -ne 0) {
    throw "Claude failed with exit code $LASTEXITCODE"
}