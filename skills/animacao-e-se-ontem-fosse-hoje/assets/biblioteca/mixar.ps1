# Junta o video mudo com a voz, a musica e os efeitos feitos por codigo.
#   .\mixar.ps1                 usa saida\cenas-final\mudo.mp4 e grava ..\historias\01-ratos-final.mp4
#   .\mixar.ps1 -Rascunho       usa o video de rascunho
# A voz manda: a musica fica perto de 19 LU abaixo dela e os efeitos perto de 13. Volume final: -14 LUFS, pico ate -1 dBTP.
param([switch]$Rascunho, [string]$Historia = 'ratos', [string]$Nome = '01-ratos', [double]$Musica = -19, [double]$Efeitos = -13, [switch]$SoMedir)
$ErrorActionPreference = 'Stop'; Set-Location $PSScriptRoot
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
$tipo = if ($Rascunho) { 'rascunho' } else { 'final' }; $video = "saida\cenas-$tipo\mudo.mp4"; $voz = "..\historias\$Nome-voz.mp3"; $som = 'saida\som'; $destino = "..\historias\$Nome-$tipo.mp4"
New-Item -ItemType Directory -Force $som | Out-Null
function Get-Volume([string]$a) { $ErrorActionPreference = 'Continue'; $t = (& cmd /c "ffmpeg -hide_banner -nostats -i `"$a`" -af ebur128=peak=true -f null - 2>&1") -join "`n"; $r = $t.Substring($t.LastIndexOf('Summary:')); [pscustomobject]@{ I = [double][regex]::Match($r, 'I:\s+(-?[\d.]+) LUFS').Groups[1].Value; Pico = [double][regex]::Match($r, 'Peak:\s+(-?[\d.]+) dBFS').Groups[1].Value } }
& ffmpeg -v error -y -i $voz -ac 1 -ar 48000 -f f32le "$som\voz.f32"; if ($LASTEXITCODE) { throw 'nao abriu a voz' }
if (-not $SoMedir) { & g++ -std=c++20 -O2 -static "cenas\${Historia}_som.cpp" -o "saida\${Historia}_som.exe"; if ($LASTEXITCODE) { throw 'o som nao compilou' }; & ".\saida\${Historia}_som.exe" $som "$som\voz.f32"; if ($LASTEXITCODE) { throw 'o som nao foi gerado' } }
$dur = [double](& ffprobe -v error -show_entries format=duration -of csv=p=0 $video); $c = [Globalization.CultureInfo]::InvariantCulture; $d = $dur.ToString('0.000', $c)
$v = Get-Volume $voz; $m = Get-Volume "$som\musica.wav"; $e = Get-Volume "$som\efeitos.wav"
$gm = ($v.I + $Musica - $m.I).ToString('0.00', $c); $ge = ($v.I + $Efeitos - $e.I).ToString('0.00', $c)
# efeitos com pico controlado antes de entrar, para um baque nao abaixar a voz
$mistura = "[0:a]aresample=48000,aformat=channel_layouts=mono,pan=stereo|c0=c0|c1=c0,apad[v];[1:a]volume=${gm}dB,equalizer=f=2500:t=q:w=0.8:g=-3[m];[2:a]volume=${ge}dB,alimiter=limit=0.35:level=0:attack=2:release=60[e];[v][m][e]amix=inputs=3:normalize=0:duration=longest,atrim=0:$d"
& ffmpeg -v error -y -i $voz -i "$som\musica.wav" -i "$som\efeitos.wav" -filter_complex $mistura -c:a pcm_f32le "$som\mistura.wav"; if ($LASTEXITCODE) { throw 'a mistura falhou' }
$alvo = -14; $g = $alvo - (Get-Volume "$som\mistura.wav").I
for ($i = 0; $i -lt 4; $i++) { $gs = $g.ToString('0.00', $c); & ffmpeg -v error -y -i "$som\mistura.wav" -af "volume=${gs}dB,aresample=192000,alimiter=limit=0.84:level=0:attack=3:release=80,aresample=48000" -c:a pcm_s24le "$som\master.wav"; $f = Get-Volume "$som\master.wav"; if ([math]::Abs($f.I - $alvo) -lt .15) { break }; $g += $alvo - $f.I }
& ffmpeg -v error -y -i $video -i "$som\master.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -ar 48000 -movflags +faststart -t $d $destino; if ($LASTEXITCODE) { throw 'nao juntou o som com o video' }
$f = Get-Volume $destino; "voz {0:0.0} LUFS | musica {1:0.0} dB | efeitos {2:0.0} dB | final {3:0.0} LUFS, pico {4:0.0} dBTP | {5}" -f $v.I, [double]$gm, [double]$ge, $f.I, $f.Pico, $destino
