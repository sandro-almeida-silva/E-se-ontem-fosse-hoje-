# Marca o segundo de cada palavra da voz gravada, sem mandar o audio para fora do computador.
#   tempos_da_voz.ps1 -Narracao C:\videos\historias\02-tema-narracao.txt -Audio C:\...\gravacao.mp3
# Copia o audio para NN-tema-voz.mp3 e grava NN-tema-tempos.json e NN-tema-tempos.md ao lado da narracao.
# Se houver um modelo Whisper no computador, mostra tambem a transcricao, para conferir se a fala e igual ao texto.
param([Parameter(Mandatory)][string]$Narracao, [Parameter(Mandatory)][string]$Audio, [string]$Destino = '', [switch]$SemTranscricao)
$ErrorActionPreference = 'Stop'; [Console]::OutputEncoding = [Text.Encoding]::UTF8
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
$Narracao = (Resolve-Path $Narracao).Path; $Audio = (Resolve-Path $Audio).Path
if ($Narracao -notmatch '-narracao\.txt$') { throw 'A narracao precisa se chamar NN-tema-narracao.txt.' }
if ($Destino) { New-Item -ItemType Directory -Force $Destino | Out-Null; $copia = Join-Path (Resolve-Path $Destino).Path (Split-Path $Narracao -Leaf); if ($copia -ne $Narracao) { Copy-Item $Narracao $copia -Force }; $Narracao = $copia }
$voz = $Narracao -replace '-narracao\.txt$', '-voz.mp3'
if ($Audio -ne $voz) { if ([IO.Path]::GetExtension($Audio) -eq '.mp3') { Copy-Item $Audio $voz -Force } else { & ffmpeg -v error -y -i $Audio -c:a libmp3lame -q:a 1 $voz; if ($LASTEXITCODE) { throw 'nao converti o audio' } } }
$t = Join-Path $env:TEMP ('tempos_' + [guid]::NewGuid().ToString('N').Substring(0, 8)); New-Item -ItemType Directory $t | Out-Null
try {
    & ffmpeg -v error -y -i $voz -ac 1 -ar 16000 -c:a pcm_s16le -bitexact "$t\voz16.wav"; if ($LASTEXITCODE) { throw 'nao abri o audio' }
    $dur = & ffprobe -v error -show_entries format=duration -of csv=p=0 $voz
    # frases: corta em qualquer pontuacao; a guia fala melhor sem ela
    $txt = [IO.File]::ReadAllText($Narracao, [Text.Encoding]::UTF8).Trim() -replace '\s+', ' '
    $frases = [regex]::Split($txt, '(?<=[.,;:!?])\s+') | ForEach-Object { ($_ -replace '[.,;:!?"]', '').Trim() } | Where-Object { $_ }
    [IO.File]::WriteAllLines("$t\frases.txt", [string[]]$frases, (New-Object Text.UTF8Encoding $false))
    $c = Start-Process g++ "-std=c++20 -O2 -static `"$PSScriptRoot\voz\alinha.cpp`" -o `"$t\alinha.exe`"" -NoNewWindow -PassThru; $null = $c.Handle
    & powershell -NoProfile -ExecutionPolicy Bypass -File "$PSScriptRoot\voz\fala_guia.ps1" -Pasta $t; if ($LASTEXITCODE) { throw 'a fala guia falhou' }
    $c.WaitForExit(); if ($c.ExitCode) { throw 'alinha.cpp nao compilou' }
    & cmd /c "`"$t\alinha.exe`" `"$t`" > `"$t\alinhado.txt`""; if ($LASTEXITCODE) { throw 'o alinhamento falhou' }
    & cmd /c "ffmpeg -hide_banner -nostats -i `"$t\voz16.wav`" -af silencedetect=n=-38dB:d=0.12 -f null - > `"$t\silencios.txt`" 2>&1"
    & node "$PSScriptRoot\voz\escreve_tempos.mjs" $t $Narracao $dur; if ($LASTEXITCODE) { throw 'nao gravei os tempos' }
    if (-not $SemTranscricao) {
        $m = Get-ChildItem "$env:USERPROFILE\.cache\huggingface\hub\models--openai--whisper-*\snapshots\*\model.safetensors" -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($m) {
            & node "$PSScriptRoot\voz\converte_whisper.mjs" $m.DirectoryName "$t\modelo.bin" | Out-Null
            Push-Location $t; & cmd /c "ffmpeg -v error -y -i voz16.wav -af whisper=model=modelo.bin:language=pt:queue=30:destination=fala.txt:format=text -f null - 2>nul"; Pop-Location
            if (Test-Path "$t\fala.txt") { 'Transcricao, para comparar com a narracao:'; [IO.File]::ReadAllText("$t\fala.txt", [Text.Encoding]::UTF8) }
        } else { 'Sem modelo Whisper neste computador: confira de ouvido se a fala e igual ao texto.' }
    }
} finally { Remove-Item $t -Recurse -Force -ErrorAction SilentlyContinue }
