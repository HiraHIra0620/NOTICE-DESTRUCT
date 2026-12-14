# tkaファイルのルートモーション(水平移動)を除去して、その場アニメーションに変換するツール。
#
# 使い方:
#   inplace_tka.bat <tkaファイルまたはフォルダ> [-Bone <番号>] [-DryRun]
#
#   - フォルダを指定すると、そのフォルダ内の *.tka をすべて処理します。
#   - 変換前のファイルは <ファイル名>.tka.bak にバックアップされます(既にある場合は上書きしません)。
#   - Z(上方向)の移動は残すので、走りの上下動などはそのまま残ります。
#   - -Bone で移動を持っているボーン番号を指定できます(既定は 0 = ルートボーン)。
#   - 水平移動が -MinSpan 未満(既定 5)のクリップは誤変換防止のためスキップします。
#   - -Force を付けると必ず変換します。
#   - -DryRun を付けると、書き換えずに結果だけ表示します。
#
# 例:
#   inplace_tka.bat "C:\...\Game\Assets\animData\zombieRun.tka"
#   inplace_tka.bat "C:\...\Game\Assets\animData" -DryRun
#   inplace_tka.bat "C:\...\Game\Assets\animData\some.tka" -Bone 1

param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$Path,
    [int]$Bone = 0,
    [double]$MinSpan = 5.0,
    [switch]$Force,
    [switch]$DryRun
)

$ErrorActionPreference = "Stop"

$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$csPath = Join-Path $here "TkaInPlace.cs"
if (-not (Test-Path $csPath)) {
    Write-Error "TkaInPlace.cs not found: $csPath"
    exit 1
}

$cs = Get-Content $csPath -Raw -Encoding UTF8
Add-Type -TypeDefinition $cs -Language CSharp

$files = @()
if (Test-Path $Path -PathType Container) {
    $files = @(Get-ChildItem $Path -Filter *.tka -File | Sort-Object Name)
}
elseif (Test-Path $Path -PathType Leaf) {
    $files = @(Get-Item $Path)
}
else {
    Write-Error "path not found: $Path"
    exit 1
}

if ($files.Count -eq 0) {
    Write-Host "no .tka files found."
    exit 0
}

Write-Host "===== scan ====="
foreach ($f in $files) {
    Write-Host ([TkaInPlace]::Scan($f.FullName))
}

Write-Host ""
Write-Host "===== convert (bone $Bone) ====="
foreach ($f in $files) {
    $sp = [TkaInPlace]::SpanOf($f.FullName, $Bone)
    $horiz = [Math]::Max($sp[0], $sp[1])
    if ($horiz -lt 1e-6) {
        Write-Host ("  " + $f.Name + " : bone $Bone has no translation, skipped")
        continue
    }
    if ($horiz -lt $MinSpan -and -not $Force) {
        Write-Host ("  " + $f.Name + " : horizontal span " + $horiz.ToString("F2") + " < " + $MinSpan + ", skipped (use -Force to convert)")
        continue
    }
    Write-Host ([TkaInPlace]::RunBone($f.FullName, (-not $DryRun), $Bone)).TrimEnd()
}

Write-Host ""
if ($DryRun) { Write-Host "DryRun: nothing written." } else { Write-Host "done." }
