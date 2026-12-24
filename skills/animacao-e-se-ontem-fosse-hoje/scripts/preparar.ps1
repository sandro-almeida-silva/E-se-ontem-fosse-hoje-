# Confere as ferramentas e a biblioteca do canal. Rode no comeco de todo trabalho.
#   preparar.ps1                         usa C:\videos
#   preparar.ps1 -Raiz D:\canal          usa outra pasta
#   preparar.ps1 -Rapido                 so confere, sem compilar a cena aprovada
# Se a biblioteca nao existir, restaura a copia guardada na skill. Nunca sobrescreve uma biblioteca que ja existe.
param([string]$Raiz = 'C:\videos', [switch]$Rapido)
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
$falta = foreach ($f in 'g++', 'ffmpeg', 'ffprobe', 'node') { if (-not (Get-Command $f -ErrorAction SilentlyContinue)) { $f } }
if ($falta) { "FALTA instalar: $($falta -join ', '). Explique ao usuario para que serve e peca permissao antes."; exit 1 }
$b = Join-Path $Raiz 'biblioteca'; $copia = Join-Path (Split-Path $PSScriptRoot) 'assets\biblioteca'
if (Test-Path "$b\biblioteca.h") { "Biblioteca em uso: $b" }
elseif ((Test-Path $b) -and (Get-ChildItem $b -Force | Select-Object -First 1)) { "PARADO: $b existe, tem arquivos e nao e a biblioteca. Pergunte ao usuario onde ela esta."; exit 1 }
else { New-Item -ItemType Directory -Force $b | Out-Null; Copy-Item "$copia\*" $b -Recurse; "Biblioteca restaurada da copia da skill em $b" }
foreach ($p in "$b\saida", "$b\fichas", "$b\catalogo", (Join-Path $Raiz 'historias')) { New-Item -ItemType Directory -Force $p | Out-Null }
if (-not $Rapido) { & powershell -NoProfile -ExecutionPolicy Bypass -File "$b\compilar.ps1"; if ($LASTEXITCODE) { 'A cena aprovada nao saiu identica: descubra o motivo antes de desenhar.'; exit 1 } }
'Tudo pronto.'
