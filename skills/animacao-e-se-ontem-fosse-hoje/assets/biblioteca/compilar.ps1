# Uso:
#   .\compilar.ps1                      compila a cena aprovada e confere se ela continua identica
#   .\compilar.ps1 -Cena nome_da_cena   compila cenas\nome_da_cena.cpp e gera saida\nome_da_cena.png
#   .\compilar.ps1 -Catalogo            refaz as imagens de catalogo\
#   .\compilar.ps1 -Fichas              refaz as fichas e os videos de expressao em fichas\ (-Quem vendedor: so um)
#   .\compilar.ps1 -Elenco              refaz fichas\elenco.png, com todos os corpos lado a lado
#   .\compilar.ps1 -Angulos             refaz fichas\vendedor_angulos.png
#   .\compilar.ps1 -Roupas              refaz fichas\guarda_roupa.png
#   .\compilar.ps1 -Escala              confere o tamanho das casas e arvores e o angulo das sombras
#   .\compilar.ps1 -Maos                confere a anatomia e os gestos e refaz fichas\maos.png
#   .\compilar.ps1 -Epocas              confere se ninguem veste algo fora do seu ano e refaz fichas\epocas.png
param([string]$Cena = 'cozinha_agua_fresca', [switch]$Catalogo, [switch]$Fichas, [switch]$Elenco, [switch]$Angulos, [switch]$Roupas, [switch]$Escala, [switch]$Maos, [switch]$Epocas, [string[]]$Quem = @('nena', 'vendedor'))
$env:Path = [Environment]::GetEnvironmentVariable('Path','Machine') + ';' + [Environment]::GetEnvironmentVariable('Path','User') + ";$env:LOCALAPPDATA\Microsoft\WinGet\Links"
$raiz = $PSScriptRoot; $saida = Join-Path $raiz 'saida'; New-Item -ItemType Directory -Force $saida | Out-Null
if ($Fichas) {
    $c = 'ficha', 'ficha_animada' | ForEach-Object { $p = Start-Process g++ '-std=c++20', '-O2', "ferramentas/$_.cpp", '-o', "saida/$_.exe", '-lgdi32' -WorkingDirectory $raiz -NoNewWindow -PassThru; $null = $p.Handle; $p }
    $c | ForEach-Object { $_.WaitForExit() }; if ($c | Where-Object { $_.ExitCode }) { Write-Output 'Falhou ao compilar.'; exit 1 }
    $partes = 8; $simultaneos = [math]::Max(1, [math]::Min(7, [Environment]::ProcessorCount - 2)); $fila = @()
    foreach ($q in $Quem) { $fila += , @('ficha', $q, "$q.ppm"); 0..($partes - 1) | ForEach-Object { $fila += , @('ficha_animada', $q, "${q}_$_.mp4", $_, $partes) } }
    $ativos = @(); $falhas = 0
    foreach ($j in $fila) {
        while (@($ativos | Where-Object { -not $_.HasExited }).Count -ge $simultaneos) { Start-Sleep -Milliseconds 100 }
        $p = Start-Process "$saida\$($j[0]).exe" $j[1..($j.Count - 1)] -WorkingDirectory $saida -NoNewWindow -PassThru; $null = $p.Handle; $ativos += $p
    }
    $ativos | ForEach-Object { $_.WaitForExit(); if ($_.ExitCode) { $falhas++ } }; if ($falhas) { Write-Output "Falhou: $falhas partes."; exit 1 }
    foreach ($q in $Quem) {
        $destino = if ($q -eq 'nena') { 'dona_nena' } else { 'vendedor' }
        0..($partes - 1) | ForEach-Object { "file '${q}_$_.mp4'" } | Out-File "$saida\$q.txt" -Encoding ascii
        ffmpeg -v error -y -f concat -i "$saida\$q.txt" -c copy -movflags +faststart "$raiz\fichas\${destino}_expressoes.mp4"; if ($LASTEXITCODE) { exit 1 }
        ffmpeg -v error -y -i "$saida\$q.ppm" "$raiz\fichas\${destino}_ficha.png"; if ($LASTEXITCODE) { exit 1 }
        Remove-Item "$saida\$q.txt", "$saida\$q.ppm", "$saida\${q}_?.mp4"
    }
    Write-Output "Fichas e videos prontos em $raiz\fichas"; exit 0
}
if ($Elenco) {
    g++ -std=c++20 -O2 "$raiz\ferramentas\elenco.cpp" -o "$saida\elenco.exe" -lgdi32; if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
    & "$saida\elenco.exe" "$saida\elenco.ppm"; if ($LASTEXITCODE) { Write-Output 'Personagem fora da proporcao.'; exit 1 }
    ffmpeg -v error -y -i "$saida\elenco.ppm" "$raiz\fichas\elenco.png"; if ($LASTEXITCODE) { exit 1 }; Remove-Item "$saida\elenco.ppm"; Write-Output "Pronto: $raiz\fichas\elenco.png"; exit 0
}
if ($Angulos) {
    g++ -std=c++20 -O2 "$raiz\ferramentas\angulos.cpp" -o "$saida\angulos.exe" -lgdi32; if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
    & "$saida\angulos.exe" "$saida\angulos.ppm"; if ($LASTEXITCODE) { exit 1 }
    ffmpeg -v error -y -i "$saida\angulos.ppm" "$raiz\fichas\vendedor_angulos.png"; if ($LASTEXITCODE) { exit 1 }; Remove-Item "$saida\angulos.ppm"; Write-Output "Pronto: $raiz\fichas\vendedor_angulos.png"; exit 0
}
if ($Roupas) {
    g++ -std=c++20 -O2 "$raiz\ferramentas\guarda_roupa.cpp" -o "$saida\guarda_roupa.exe" -lgdi32; if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
    & "$saida\guarda_roupa.exe" "$saida\guarda_roupa.ppm"; if ($LASTEXITCODE) { exit 1 }
    ffmpeg -v error -y -i "$saida\guarda_roupa.ppm" "$raiz\fichas\guarda_roupa.png"; if ($LASTEXITCODE) { exit 1 }; Remove-Item "$saida\guarda_roupa.ppm"; Write-Output "Pronto: $raiz\fichas\guarda_roupa.png"; exit 0
}
if ($Escala) {
    g++ -std=c++20 -O2 "$raiz\ferramentas\escala.cpp" -o "$saida\escala.exe" -lgdi32; if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
    & "$saida\escala.exe"; exit $LASTEXITCODE
}
if ($Maos) {
    g++ -std=c++20 -O2 "$raiz\ferramentas\maos.cpp" -o "$saida\maos.exe" -lgdi32; if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
    & "$saida\maos.exe" medir; if ($LASTEXITCODE) { exit 1 }; & "$saida\maos.exe" "$saida\maos.ppm"; if ($LASTEXITCODE) { exit 1 }
    ffmpeg -v error -y -i "$saida\maos.ppm" "$raiz\fichas\maos.png"; if ($LASTEXITCODE) { exit 1 }; Remove-Item "$saida\maos.ppm"; Write-Output "Pronto: $raiz\fichas\maos.png"; exit 0
}
if ($Epocas) {
    g++ -std=c++20 -O2 "$raiz\ferramentas\epocas.cpp" -o "$saida\epocas.exe" -lgdi32; if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
    & "$saida\epocas.exe" medir; if ($LASTEXITCODE) { exit 1 }; & "$saida\epocas.exe" "$saida\epocas.ppm"; if ($LASTEXITCODE) { exit 1 }
    ffmpeg -v error -y -i "$saida\epocas.ppm" "$raiz\fichas\epocas.png"; if ($LASTEXITCODE) { exit 1 }; Remove-Item "$saida\epocas.ppm"; Write-Output "Pronto: $raiz\fichas\epocas.png"; exit 0
}
$nome = if ($Catalogo) { 'catalogo' } else { $Cena }
$fonte = if ($Catalogo) { "$raiz\ferramentas\catalogo.cpp" } else { "$raiz\cenas\$Cena.cpp" }
g++ -std=c++20 -O2 $fonte -o "$saida\$nome.exe" -lgdi32
if ($LASTEXITCODE) { Write-Output 'Falhou ao compilar.'; exit 1 }
if ($Catalogo) {
    $jobs = 0..2 | ForEach-Object { $p = Start-Process "$saida\catalogo.exe" ".", $_, 3 -WorkingDirectory "$raiz\catalogo" -NoNewWindow -PassThru; $null = $p.Handle; $p }
    $jobs | ForEach-Object { $_.WaitForExit() }
    if ($jobs | Where-Object { $_.ExitCode }) { Write-Output 'Falhou ao desenhar o catalogo.'; exit 1 }
    foreach ($f in Get-ChildItem "$raiz\catalogo\*.pam") { ffmpeg -v error -y -i $f.FullName ([IO.Path]::ChangeExtension($f.FullName, 'png')); if ($LASTEXITCODE) { exit 1 }; Remove-Item $f.FullName }
    Write-Output "Catalogo pronto em $raiz\catalogo"; exit 0
}
& "$saida\$nome.exe" "$saida\$nome.ppm"; if ($LASTEXITCODE) { Write-Output 'Falhou ao desenhar.'; exit 1 }
ffmpeg -v error -y -i "$saida\$nome.ppm" "$saida\$nome.png"; if ($LASTEXITCODE) { exit 1 }
Write-Output "Pronto: $saida\$nome.png"
if ($Cena -eq 'cozinha_agua_fresca') {
    $ok = (Get-FileHash "$saida\$nome.ppm" -Algorithm SHA256).Hash -eq (Get-Content "$raiz\visual\aprovado.sha256").Trim()
    if ($ok) { Write-Output 'IDENTICO ao visual aprovado.' } else { Write-Output 'DIFERENTE do visual aprovado.'; exit 1 }
}
