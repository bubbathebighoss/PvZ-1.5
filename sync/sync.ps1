# Keeps this computer's copy of PvZ 1.5 in step with GitHub.
#   sync.ps1 get    get the latest from GitHub, build it, put the exe in the game folder
#   sync.ps1 send   send this computer's edits to GitHub
# Local edits are never thrown away: they are committed here before anything is merged, and if they
# clash with GitHub's version they stay as they are. Works in Windows PowerShell 5.1: keep it ASCII.
param(
    [Parameter(Mandatory = $true)][ValidateSet('get', 'send')][string]$Action,
    [switch]$Unattended   # no questions and no waiting for Enter
)

$Repo = Split-Path -Parent $PSScriptRoot
$ArtHeader = 'src/Lawn/ModArtData.h'
$GameFolderFile = Join-Path $PSScriptRoot 'game-folder.txt'

function Say($text, $color = 'Cyan') { Write-Host ''; Write-Host $text -ForegroundColor $color }
function Stop-Here($text) { throw [System.OperationCanceledException]$text }

function Find-Git {
    # Git for Windows first: it is the one that can sign in to GitHub through the browser.
    foreach ($base in $env:ProgramFiles, "$env:LOCALAPPDATA\Programs") {
        if ($base -and (Test-Path "$base\Git\cmd\git.exe")) { return "$base\Git\cmd\git.exe" }
    }
    $found = Get-Command git -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($found) { return $found.Source }
    Stop-Here 'Git is not installed on this computer. Run the setup step first.'
}

function Invoke-Build([string]$step) {
    $bash = 'C:\msys64\usr\bin\bash.exe'
    if ($env:PVZ_BASH) { $bash = $env:PVZ_BASH }
    if (-not (Test-Path $bash)) { Stop-Here 'The build tools (MSYS2) are not installed on this computer. Run the setup step first.' }
    $env:MSYSTEM = 'UCRT64'
    $env:CHERE_INVOKING = '1'
    & $bash -lc "bash sync/build.sh $step" | Out-Host
    return ($LASTEXITCODE -eq 0)
}

function Test-Edited { return [bool](& $git status --porcelain) }

function Assert-Ready {
    $branch = & $git branch --show-current
    if ($branch -ne 'main') { Stop-Here "This folder is on the branch '$branch', not main, so I left it alone. Ask Claude to help." }
    $gitDir = & $git rev-parse --absolute-git-dir
    foreach ($busy in 'MERGE_HEAD', 'rebase-merge', 'rebase-apply', 'CHERRY_PICK_HEAD') {
        if (Test-Path (Join-Path $gitDir $busy)) { Stop-Here 'A merge was left half done in this folder, so I left it alone. Ask Claude to help.' }
    }
}

function Save-Edits([string]$message) {
    & $git add -A | Out-Host
    if ($LASTEXITCODE -ne 0) { Stop-Here 'Git could not save your edits. Nothing was lost; they are still in the folder.' }
    & $git diff --cached --quiet
    if ($LASTEXITCODE -eq 0) { return }
    $file = [IO.Path]::GetTempFileName()
    [IO.File]::WriteAllText($file, $message)
    & $git commit --quiet -F $file | Out-Host
    $ok = $LASTEXITCODE -eq 0
    Remove-Item $file
    if (-not $ok) { Stop-Here 'Git could not save your edits. Nothing was lost; they are still in the folder.' }
}

# Brings GitHub's version in. Returns 'ok', 'offline' or 'clash'. Edits must be committed first.
function Merge-Latest {
    & $git fetch --quiet origin | Out-Host
    if ($LASTEXITCODE -ne 0) { return 'offline' }
    & $git merge --quiet --no-edit origin/main | Out-Null
    if ($LASTEXITCODE -eq 0) { return 'ok' }

    # ModArtData.h is generated from mod-art/, so when only that clashes it can just be made again.
    $clashes = @(& $git diff --name-only --diff-filter=U)
    if ($clashes.Count -eq 1 -and $clashes[0] -eq $ArtHeader) {
        & $git checkout --quiet --ours -- $ArtHeader | Out-Host
        if (Invoke-Build 'art') {
            & $git add -- $ArtHeader | Out-Host
            & $git commit --quiet --no-edit | Out-Host
            if ($LASTEXITCODE -eq 0) { return 'ok' }
        }
    }
    & $git merge --abort | Out-Host
    return 'clash'
}

function Find-GameFolder {
    if (Test-Path $GameFolderFile) {
        $saved = (Get-Content $GameFolderFile -Raw).Trim()
        if ($saved -and (Test-Path -LiteralPath (Join-Path $saved 'main.pak'))) { return $saved }
    }
    $places = 'Downloads', 'Desktop', 'Documents' | ForEach-Object { Join-Path $HOME $_ } | Where-Object { Test-Path $_ }
    # Several copies: the one with the newest mod exe is the one being played.
    $folder = Get-ChildItem $places -Filter main.pak -File -Recurse -Depth 4 -ErrorAction SilentlyContinue |
        ForEach-Object { $_.DirectoryName } |
        Sort-Object -Descending {
            $exe = Get-ChildItem -LiteralPath $_ -Filter 'PvZ-1.5*.exe' | Sort-Object LastWriteTime | Select-Object -Last 1
            if ($exe) { $exe.LastWriteTime.Ticks } else { 0 }
        } | Select-Object -First 1
    if (-not $folder -and -not $Unattended) {
        Say 'I could not find the game. Pick the folder that has main.pak in it.' 'Yellow'
        Add-Type -AssemblyName System.Windows.Forms
        $dialog = New-Object System.Windows.Forms.FolderBrowserDialog
        $dialog.Description = 'Pick the game folder (the one with main.pak in it)'
        if ($dialog.ShowDialog() -eq 'OK' -and (Test-Path -LiteralPath (Join-Path $dialog.SelectedPath 'main.pak'))) {
            $folder = $dialog.SelectedPath
        }
    }
    if ($folder) { [IO.File]::WriteAllText($GameFolderFile, $folder) }
    return $folder
}

function Install-Exe {
    $exe = Get-ChildItem (Join-Path $Repo 'build') -Filter 'PvZ-1.5-v*.exe' | Select-Object -First 1
    $folder = Find-GameFolder
    if (-not $folder) {
        Say "Built $($exe.Name), but I don't know where the game is. The exe is here: $($exe.FullName)" 'Yellow'
        return
    }
    try { Copy-Item -LiteralPath $exe.FullName -Destination $folder -Force -ErrorAction Stop }
    catch { Stop-Here "The game is built, but I could not copy it to $folder. If the game is open, close it and run this again." }
    $target = Join-Path $folder $exe.Name
    try {
        $shortcut = (New-Object -ComObject WScript.Shell).CreateShortcut((Join-Path ([Environment]::GetFolderPath('Desktop')) 'Play PvZ 1.5.lnk'))
        $shortcut.TargetPath = $target
        $shortcut.WorkingDirectory = $folder
        $shortcut.Save()
    } catch { }
    Say "Done! The game is ready: $target" 'Green'
}

function Get-Latest {
    if (Test-Edited) {
        Say 'Keeping your edits safe...'
        Save-Edits 'Edits saved before getting the latest'
    }
    Say 'Getting the latest from GitHub...'
    $result = Merge-Latest
    if ($result -eq 'offline') { Say 'I could not reach GitHub, so I am building the version that is already here.' 'Yellow' }

    Say 'Building the game. The first time takes a while.'
    if (-not (Invoke-Build 'check')) {
        # MSYS2 can close itself in the middle of its first update, so it may take more than one go.
        foreach ($try in 1..3) { if (Invoke-Build 'deps') { break } }
        if (-not (Invoke-Build 'check')) { Stop-Here 'The build tools did not install. Check the internet and run this again.' }
    }
    if (-not (Invoke-Build 'art')) { Stop-Here 'A picture in mod-art could not be packed into the game. See the message above.' }
    if (-not (Invoke-Build 'build')) { Stop-Here 'The game did not build. Copy the red error text above and show it to Claude.' }
    Install-Exe

    if ($result -eq 'clash') {
        Say 'You and another computer changed the same thing, so I built YOUR version without the new stuff from GitHub. Nothing was lost. Click Send My Changes, then ask Claude to combine them.' 'Yellow'
    } elseif ((Test-Edited) -or [int](& $git rev-list --count origin/main..HEAD) -gt 0) {
        Say 'This computer has edits the other computers do not have yet. Click Send My Changes when you are ready.' 'Yellow'
    }
}

function Send-Changes {
    # Pack any new or changed pictures first, so the other computers and Claude get them too.
    if (& $git status --porcelain -- mod-art) { [void](Invoke-Build 'art') }
    # Everything GitHub does not have yet, including edits Get Latest already saved here.
    $base = & $git merge-base HEAD origin/main
    $files = @(& $git -c core.quotepath=off diff --name-only $base) + @(& $git -c core.quotepath=off ls-files --others --exclude-standard)
    if ($files.Count -gt 0) {
        Say 'These files will go to GitHub, where anyone can see them:'
        $files | Sort-Object -Unique | ForEach-Object { Write-Host "  $_" }
        $message = ''
        if (-not $Unattended) {
            if ((Read-Host 'Send them? Type y and press Enter') -notmatch '^\s*y') { Stop-Here 'Nothing was sent. Your edits are still here.' }
            if (Test-Edited) { $message = (Read-Host 'What did you change? (or just press Enter)').Trim() }
        }
        if (-not $message) { $message = 'Edits from ' + (Get-Date -Format 'MMMM d, h:mm tt') }
        Save-Edits $message
    }

    Say 'Checking GitHub for changes from the other computers...'
    foreach ($try in 1..3) {
        $result = Merge-Latest
        if ($result -eq 'offline') { Stop-Here 'I could not reach GitHub. Your edits are saved here; run this again when the internet works.' }
        if ($result -eq 'clash') {
            $branch = 'saved/' + (& $git rev-parse --short HEAD)
            & $git push --quiet origin "HEAD:refs/heads/$branch" | Out-Host
            if ($LASTEXITCODE -ne 0) { Stop-Here 'Your edits clash with another computer''s, and GitHub did not take them. They are still saved here. Ask Claude to help.' }
            Say "You and another computer changed the same thing. Your edits are safe on GitHub as '$branch'. Tell Claude: combine $branch into main." 'Yellow'
            return
        }
        if ([int](& $git rev-list --count origin/main..HEAD) -eq 0) { Say 'There is nothing to send. GitHub already has everything.' 'Green'; return }
        & $git push --quiet origin HEAD:refs/heads/main | Out-Host
        if ($LASTEXITCODE -eq 0) { Say 'Sent! Click Get Latest on the other computers to get it there.' 'Green'; return }
        # Another computer may have sent something in between: get that and try again.
    }
    Stop-Here 'GitHub did not take your edits. They are still saved here. If a sign-in window opened, sign in as bubbathebighoss and run this again.'
}

$code = 0
Push-Location $Repo
try {
    $git = Find-Git
    Assert-Ready
    if ($Action -eq 'get') { Get-Latest } else { Send-Changes }
} catch [System.OperationCanceledException] {
    Say $_.Exception.Message 'Yellow'
    $code = 1
} catch {
    Say "Something went wrong: $_" 'Red'
    Write-Host $_.ScriptStackTrace
    $code = 1
} finally { Pop-Location }
if (-not $Unattended) { Write-Host ''; [void](Read-Host 'Press Enter to close') }
exit $code
