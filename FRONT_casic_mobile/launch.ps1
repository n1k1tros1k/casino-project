$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$profileDir = Join-Path $root ".browser-profile"
$port = 5500
$serverAddress = "127.0.0.1"
$serverUrl = "http://{0}:{1}/login.html" -f $serverAddress, $port

$browserCandidates = @(
  "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
  "C:\Program Files\Microsoft\Edge\Application\msedge.exe",
  "C:\Program Files\Google\Chrome\Application\chrome.exe",
  "C:\Program Files (x86)\Google\Chrome\Application\chrome.exe"
)

$browserPath = $browserCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $browserPath) {
  Write-Host "Browser not found. Install Edge or Chrome, or edit launch.ps1."
  exit 1
}

if (-not (Get-Command python -ErrorAction SilentlyContinue)) {
  Write-Host "Python not found in PATH."
  exit 1
}

New-Item -ItemType Directory -Path $profileDir -Force | Out-Null

Get-CimInstance Win32_Process -Filter "name='python.exe'" |
  Where-Object { $_.CommandLine -match '-m\s+http\.server\s+5500(\s|$)' } |
  ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }

$python = Start-Process -FilePath "python" `
  -ArgumentList @("-m", "http.server", $port, "--bind", $serverAddress) `
  -WorkingDirectory $root `
  -PassThru `
  -WindowStyle Hidden

try {
  $response = $null

  for ($i = 0; $i -lt 50; $i += 1) {
    if ($python.HasExited) {
      throw "Local server exited early."
    }

    try {
      $response = Invoke-WebRequest -UseBasicParsing -Uri $serverUrl -TimeoutSec 2
      if ($response.StatusCode -ge 200) {
        break
      }
    } catch {
      Start-Sleep -Milliseconds 200
    }
  }

  if (-not $response -or $response.StatusCode -lt 200) {
    throw "Local server did not answer on time."
  }

  $browser = Start-Process -FilePath $browserPath `
    -ArgumentList @("--new-window", "--user-data-dir=$profileDir", $serverUrl) `
    -PassThru

  Write-Host "CASICH started on $serverUrl"
  Write-Host "Close the opened browser window to stop the local server."
  Write-Host "Browser profile: $profileDir"

  Wait-Process -Id $browser.Id
} finally {
  if ($python -and -not $python.HasExited) {
    Stop-Process -Id $python.Id -Force
  }
}
