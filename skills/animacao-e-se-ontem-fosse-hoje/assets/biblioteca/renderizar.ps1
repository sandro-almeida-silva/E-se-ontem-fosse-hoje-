# Renderiza a historia: cada cena num arquivo separado, com todos os nucleos do processador.
#   .\renderizar.ps1                rascunho, 540 x 960
#   .\renderizar.ps1 -Final         1080 x 1920, compilado no modo otimizado (-O3)
#   .\renderizar.ps1 -Final -Cenas 3,12     so estas cenas
# Saida: saida\cenas-rascunho ou saida\cenas-final (cena-01.mp4 ...) e o video mudo, com as cenas juntas.
param([switch]$Final, [string]$Historia = 'ratos', [int[]]$Cenas = @(), [int]$Bloco = 12)
$ErrorActionPreference = 'Stop'; Set-Location $PSScriptRoot
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
$nome = if ($Final) { 'final' } else { 'rascunho' }; $exe = "saida\${Historia}_$nome.exe"; $dir = "saida\cenas-$nome"; $tmp = "$dir\partes"; New-Item -ItemType Directory -Force $tmp | Out-Null
$op = if ($Final) { @('-O3', '-flto') } else { @('-O2', '-DTELA_L=540', '-DTELA_A=960', '-DTELA_TOPO=50') }
if (Test-Path $exe) { Remove-Item $exe }
& g++ -std=c++20 @op "cenas\$Historia.cpp" -o $exe -lgdi32; if ($LASTEXITCODE) { throw 'nao compilou' }
$medida = & ".\$exe" medir; if ($LASTEXITCODE) { $medida; throw 'a conferencia das cenas falhou' }
$quadros = @{}; foreach ($l in $medida) { if ($l -match '^cena\s+(\d+).*, (\d+) quadros') { $quadros[[int]$matches[1]] = [int]$matches[2] } }
if (-not $Cenas) { $Cenas = $quadros.Keys | Sort-Object }
# fila: blocos curtos, para nenhum nucleo ficar esperando
$fila = New-Object Collections.Queue; foreach ($c in $Cenas) { $n = [math]::Ceiling($quadros[$c] / $Bloco); 0..($n - 1) | ForEach-Object { $fila.Enqueue(@($c, $_, $n)) } }
$total = $fila.Count; $vagas = [Environment]::ProcessorCount; $rodando = @(); $relogio = [Diagnostics.Stopwatch]::StartNew()
while ($fila.Count -or $rodando) {
    while ($fila.Count -and $rodando.Count -lt $vagas) { $t = $fila.Dequeue(); $p = Start-Process ".\$exe" ("cena {0}\c{1:00}-{2:00}.mp4 {1} {2} {3}" -f $tmp, $t[0], $t[1], $t[2]) -NoNewWindow -PassThru; $null = $p.Handle; $p.PriorityClass = 'BelowNormal'; $rodando += $p }
    Start-Sleep -Milliseconds 60; foreach ($p in $rodando) { if ($p.HasExited -and $p.ExitCode) { throw "um bloco falhou: codigo $($p.ExitCode)" } }; $rodando = @($rodando | Where-Object { -not $_.HasExited })
}
foreach ($c in $Cenas) { $n = [math]::Ceiling($quadros[$c] / $Bloco); $lista = "$tmp\c$('{0:00}' -f $c).txt"; (0..($n - 1) | ForEach-Object { "file 'c{0:00}-{1:00}.mp4'" -f $c, $_ }) | Set-Content -Encoding ascii $lista; & ffmpeg -v error -y -f concat -safe 0 -i $lista -c copy ("$dir\cena-{0:00}.mp4" -f $c); if ($LASTEXITCODE) { throw "cena $c nao juntou" } }
$todas = $quadros.Keys | Sort-Object; $falta = $todas | Where-Object { -not (Test-Path ("$dir\cena-{0:00}.mp4" -f $_)) }
if (-not $falta) { ($todas | ForEach-Object { "file 'cena-{0:00}.mp4'" -f $_ }) | Set-Content -Encoding ascii "$dir\lista.txt"; & ffmpeg -v error -y -f concat -safe 0 -i "$dir\lista.txt" -c copy "$dir\mudo.mp4"; if ($LASTEXITCODE) { throw 'o video nao juntou' } }
$erradas = foreach ($c in $Cenas) { $q = & ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 ("$dir\cena-{0:00}.mp4" -f $c); if ([int]$q -ne $quadros[$c]) { "cena $c tem $q quadros, devia ter $($quadros[$c])" } }
if ($erradas) { $erradas; throw 'faltam quadros' }
"{0} cenas em {1}, {2} blocos em {3} nucleos, {4:0} s" -f $Cenas.Count, $dir, $total, $vagas, $relogio.Elapsed.TotalSeconds
