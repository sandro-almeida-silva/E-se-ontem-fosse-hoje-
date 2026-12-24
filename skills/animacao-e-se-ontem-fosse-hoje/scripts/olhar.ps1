# Desenha quadros da historia lado a lado, para olhar com zoom sem renderizar o video.
#   olhar.ps1 -Historia ratos -Tempos "0.4,2.6,8.3,21.8"                       quadros inteiros, compilados em meio tamanho
#   olhar.ps1 -Historia ratos -Tempos "2.6,8.3" -Cheio -Recorte "1080:900:0:480"   recorte largura:altura:x:y em tamanho final
# Resultado: saida\olhar.png. Recompila so quando algum arquivo mudou.
param([Parameter(Mandatory)][string]$Historia, [Parameter(Mandatory)][string]$Tempos, [switch]$Cheio, [string]$Recorte = '', [int]$Colunas = 4, [string]$Raiz = 'C:\videos')
$ErrorActionPreference = 'Stop'; Set-Location (Join-Path $Raiz 'biblioteca')
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
$tam = if ($Cheio) { 'cheio' } else { 'meio' }; $exe = "saida\${Historia}_$tam.exe"; $novo = (Get-ChildItem nucleo, personagens, objetos, cenario, cenas -Recurse -Include *.h, *.cpp | Sort-Object LastWriteTime -Descending | Select-Object -First 1).LastWriteTime
if (-not (Test-Path $exe) -or (Get-Item $exe).LastWriteTime -lt $novo) { $op = if ($Cheio) { @() } else { '-DTELA_L=540', '-DTELA_A=960', '-DTELA_TOPO=50' }; & g++ -std=c++20 -O2 @op "cenas\$Historia.cpp" -o $exe -lgdi32; if ($LASTEXITCODE) { throw 'nao compilou' } }
$m = & ".\$exe" medir; $ruim = $LASTEXITCODE; $m | Where-Object { $_ -match 'NAO|ERRO|nao existia|^total' -or ($_ -match 'quase parada ([\d.]+) s' -and [double]::Parse($matches[1], [Globalization.CultureInfo]::InvariantCulture) -gt .4) }
$ts = $Tempos -split ',' | ForEach-Object { $_.Trim() }; $d = "saida\olhar"; New-Item -ItemType Directory -Force $d | Out-Null; Get-ChildItem $d -Filter 'q*.ppm' | Remove-Item
$vagas = [math]::Max(1, [Environment]::ProcessorCount - 2); $rod = @(); $falhou = @()
for ($i = 0; $i -lt $ts.Count; $i++) { while (@($rod | Where-Object { -not $_.p.HasExited }).Count -ge $vagas) { Start-Sleep -Milliseconds 40 }; $p = Start-Process ".\$exe" ("quadro $d\q{0:00}.ppm {1}" -f $i, $ts[$i]) -NoNewWindow -PassThru; $null = $p.Handle; $rod += [pscustomobject]@{ p = $p; t = $ts[$i] } }
$rod | ForEach-Object { $_.p.WaitForExit(); if ($_.p.ExitCode) { $falhou += $_.t } }; if ($falhou) { throw "nao desenhei: $($falhou -join ', ') (fora do video?)" }
$col = [math]::Min($Colunas, $ts.Count); $lin = [math]::Ceiling($ts.Count / $col); $f = if ($Recorte) { "crop=$Recorte" } else { 'scale=540:-1' }
& ffmpeg -v error -y -i "$d\q%02d.ppm" -frames:v 1 -vf "$f,tile=${col}x$lin" 'saida\olhar.png'; if ($LASTEXITCODE) { throw 'nao montei a folha' }
"Pronto: $((Get-Item 'saida\olhar.png').FullName)"; if ($ruim) { exit 1 }
