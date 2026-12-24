# Confere o video pronto: tamanho, quadros por segundo, numero de quadros, cortes e volume. Faz a folha de quadros saida\folha_final.png.
#   conferir_final.ps1 -Nome 01-ratos -Historia ratos
param([Parameter(Mandatory)][string]$Nome, [Parameter(Mandatory)][string]$Historia, [ValidateSet('final', 'rascunho')][string]$Tipo = 'final', [string]$Raiz = 'C:\videos')
$ErrorActionPreference = 'Stop'; Set-Location (Join-Path $Raiz 'biblioteca')
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
$inv = [Globalization.CultureInfo]::InvariantCulture; $v = (Resolve-Path "..\historias\$Nome-$Tipo.mp4").Path; $ruim = @(); $exe = ".\saida\${Historia}_$Tipo.exe"; if (-not (Test-Path $exe)) { throw "Falta $exe. Rode renderizar.ps1 antes." }
$m = & $exe medir; $ini = @(); $devia = 0; foreach ($l in $m) { if ($l -match '^cena\s+\d+\s+([\d.]+) a .*, (\d+) quadros') { $ini += [double]::Parse($matches[1], $inv); $devia += [int]$matches[2] } }
$som = "$env:TEMP\conf_som.txt"; $cor = "$env:TEMP\conf_cor.txt"
$j = @((Start-Process cmd "/c ffmpeg -hide_banner -nostats -i `"$v`" -af ebur128=peak=true -vn -f null - > `"$som`" 2>&1" -NoNewWindow -PassThru), (Start-Process cmd "/c ffmpeg -hide_banner -nostats -i `"$v`" -vf `"scale=270:-1,select='gt(scene,0.22)',showinfo`" -an -f null - > `"$cor`" 2>&1" -NoNewWindow -PassThru), (Start-Process ffmpeg "-v error -y -i `"$v`" -vf `"select='not(mod(n-8,26))',scale=300:-1,tile=10x5`" -frames:v 1 saida\folha_final.png" -NoNewWindow -PassThru))
$i = (& ffprobe -v error -count_packets -select_streams v -show_entries stream=width,height,r_frame_rate,nb_read_packets -of csv=p=0 $v) -split ','; $j | ForEach-Object { $_.WaitForExit() }
"video: $($i[0])x$($i[1]), $($i[2]) quadros por segundo, $($i[3]) quadros (devia ter $devia)"; if ([int]$i[3] -ne $devia) { $ruim += 'numero de quadros' }; if ($i[2] -ne '24/1') { $ruim += 'quadros por segundo' }; if ($Tipo -eq 'final' -and "$($i[0])x$($i[1])" -ne '1080x1920') { $ruim += 'tamanho' }
$t = Get-Content $som -Raw; $t = $t.Substring($t.LastIndexOf('Summary:')); $lu = [double]::Parse([regex]::Match($t, 'I:\s+(-?[\d.]+) LUFS').Groups[1].Value, $inv); $pk = [double]::Parse([regex]::Match($t, 'Peak:\s+(-?[\d.]+) dBFS').Groups[1].Value, $inv); "som: $lu LUFS, pico $pk dBTP"; if ([math]::Abs($lu + 14) -gt .5 -or $pk -gt -1) { $ruim += 'volume' }
$c = [regex]::Matches((Get-Content $cor -Raw), 'pts_time:([\d.]+)') | ForEach-Object { [double]::Parse($_.Groups[1].Value, $inv) }; $fora = $c | Where-Object { $x = $_; -not ($ini | Where-Object { [math]::Abs($_ - $x) -lt .05 }) }
"cortes planejados: $($ini.Count - 1); mudancas bruscas achadas: $(@($c).Count)"; if ($fora) { "mudanca brusca fora de corte, olhe se e piscada ou movimento planejado: $(($fora | ForEach-Object { $_.ToString('0.00', $inv) }) -join ', ')" }
if ($ruim) { "ERRADO: $($ruim -join ', ')"; exit 1 }; "CERTO. Olhe $((Get-Item 'saida\folha_final.png').FullName)"
