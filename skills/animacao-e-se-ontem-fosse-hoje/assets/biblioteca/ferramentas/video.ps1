# Gera o video de uma cena que aceita "video saida.mp4 parte total" (exemplo: ratos_sem_audio).
# uso: .\ferramentas\video.ps1 -Cena ratos_sem_audio            rascunho 540 x 960
#      .\ferramentas\video.ps1 -Cena ratos_sem_audio -Inteiro   1080 x 1920 (bem mais demorado)
param([string]$Cena = 'ratos_sem_audio', [switch]$Inteiro, [int]$Partes = 10, [string]$Saida = '')
$env:Path = [Environment]::GetEnvironmentVariable('Path','Machine') + ';' + [Environment]::GetEnvironmentVariable('Path','User')
$raiz = Split-Path $PSScriptRoot; $tmp = Join-Path $raiz "saida\partes_$Cena"; New-Item -ItemType Directory -Force $tmp | Out-Null
if (-not $Saida) { $Saida = Join-Path $raiz "saida\$Cena.mp4" }
$tam = if ($Inteiro) { @() } else { '-DTELA_L=540','-DTELA_A=960','-DTELA_TOPO=50' }
$exe = Join-Path $tmp "$Cena.exe"
g++ -std=c++20 -O2 @tam (Join-Path $raiz "cenas\$Cena.cpp") -o $exe -lgdi32; if ($LASTEXITCODE) { exit 1 }
& $exe medir
$ps = 0..($Partes - 1) | ForEach-Object { $p = Start-Process $exe 'video', ('"{0}\p{1:d2}.mp4"' -f $tmp, $_), $_, $Partes -NoNewWindow -PassThru; $null = $p.Handle; $p.PriorityClass = 'BelowNormal'; $p }
$ruim = 0; $ps | ForEach-Object { $_.WaitForExit(); if ($_.ExitCode) { $ruim++ } }; if ($ruim) { "FALHA em $ruim partes"; exit 1 }
$lista = Join-Path $tmp 'lista.txt'; [IO.File]::WriteAllLines($lista, (0..($Partes - 1) | ForEach-Object { 'file p{0:d2}.mp4' -f $_ }))
ffmpeg -v error -y -f concat -safe 0 -i $lista -c copy -movflags +faststart $Saida; if ($LASTEXITCODE) { exit 1 }
"Pronto: $Saida"
