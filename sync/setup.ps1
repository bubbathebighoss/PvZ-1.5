# Sets a Windows computer up to work on PvZ 1.5. Run it once per computer, in PowerShell:
#   irm https://raw.githubusercontent.com/bubbathebighoss/PvZ-1.5/main/sync/setup.ps1 | iex
# Safe to run again. It installs Git and MSYS2 if they are missing, gets the mod, signs in to GitHub,
# puts "Get Latest" and "Send My Changes" on the desktop, then builds the game. Keep it ASCII.
& {
    $url = 'https://bubbathebighoss@github.com/bubbathebighoss/PvZ-1.5.git'
    if ($env:PVZ_SETUP_URL) { $url = $env:PVZ_SETUP_URL }
    $branch = 'main'
    function Say($text, $color = 'Cyan') { Write-Host ''; Write-Host $text -ForegroundColor $color }
    function Find-Git {
        foreach ($base in $env:ProgramFiles, "$env:LOCALAPPDATA\Programs") {
            if ($base -and (Test-Path "$base\Git\cmd\git.exe")) { return "$base\Git\cmd\git.exe" }
        }
    }
    function Install-Tool($id, $page) {
        if (Get-Command winget -ErrorAction SilentlyContinue) {
            winget install --id $id -e --source winget --accept-package-agreements --accept-source-agreements | Out-Host
        } else {
            Say "Windows can't install this by itself here. Install it from $page, keep every setting as it is, then run setup again." 'Yellow'
        }
    }

    if (-not (Find-Git)) { Say 'Installing Git. Say yes if Windows asks.'; Install-Tool 'Git.Git' 'https://git-scm.com/download/win' }
    $git = Find-Git
    if (-not $git) { Say 'Git is not installed yet, so setup stopped. Run it again to retry.' 'Red'; return }

    if (-not (Test-Path 'C:\msys64\usr\bin\bash.exe')) { Say 'Installing the build tools (MSYS2).'; Install-Tool 'MSYS2.MSYS2' 'https://www.msys2.org' }
    if (-not (Test-Path 'C:\msys64\usr\bin\bash.exe')) { Say 'MSYS2 is not in C:\msys64 yet, so setup stopped. Run it again to retry.' 'Red'; return }

    # A copy someone already cloned into Documents is used as it is. New ones go to C:\PvZ-1.5: no
    # spaces in the path (they can break the build) and outside OneDrive.
    $repo = 'C:\PvZ-1.5'
    $documents = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'PvZ-1.5'
    if (-not (Test-Path "$repo\.git") -and (Test-Path "$documents\.git")) { $repo = $documents }
    if (-not (Test-Path "$repo\.git")) {
        Say "Getting the mod from GitHub into $repo..."
        & $git clone --branch $branch $url $repo
        if ($LASTEXITCODE -ne 0) { Say 'The mod did not download. Check the internet and run setup again.' 'Red'; return }
    } else {
        Say "Using the copy that is already in $repo."
        & $git -C $repo remote set-url origin $url
        if (-not (Test-Path "$repo\sync\sync.ps1")) {
            # An older copy, from before these scripts. Plain git refuses here rather than lose an edit.
            & $git -C $repo pull --ff-only origin $branch
            if (-not (Test-Path "$repo\sync\sync.ps1")) { Say "The copy in $repo has edits or is on another branch, so I left it alone. Ask Claude to help." 'Yellow'; return }
        }
    }
    & $git -C $repo config user.name 'Bubba'
    & $git -C $repo config user.email '371157649+bubbathebighoss@users.noreply.github.com'

    $shell = New-Object -ComObject WScript.Shell
    foreach ($name in 'Get Latest', 'Send My Changes') {
        $shortcut = $shell.CreateShortcut((Join-Path ([Environment]::GetFolderPath('Desktop')) "PvZ - $name.lnk"))
        $shortcut.TargetPath = "$repo\$name.bat"
        $shortcut.WorkingDirectory = $repo
        $shortcut.IconLocation = "$repo\icon.ico"
        $shortcut.Save()
    }

    Say 'Signing in to GitHub. If a window opens, sign in as bubbathebighoss.'
    & $git -C $repo push --dry-run --quiet origin HEAD:refs/heads/setup-check
    if ($LASTEXITCODE -ne 0) { Say 'Not signed in yet. That is fine for getting the mod; you will be asked again when you send changes.' 'Yellow' }

    $options = @()
    if ($env:PVZ_SETUP_UNATTENDED) { $options = @('-Unattended') }
    & powershell -NoProfile -ExecutionPolicy Bypass -File "$repo\sync\sync.ps1" get @options
}
