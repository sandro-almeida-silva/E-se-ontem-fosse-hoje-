# Cria o esqueleto de uma historia nova, ja no tempo da voz: legendas, uma cena por frase e som.
#   nova_historia.ps1 -Nome 02-cacareco -Ano 1959
#   nova_historia.ps1 -Nome 02-cacareco -Ano 1959 -Trocas "4=1959,5=-,6=-"    numeros por extenso viram algarismos na legenda
# Precisa de historias\<Nome>-tempos.json (feito por tempos_da_voz.ps1).
# Cria cenas\<tema>.cpp, cenas\<tema>_som.cpp e cenas\<tema>_tempos.h. So o _tempos.h e refeito se ja existir.
param([Parameter(Mandatory)][string]$Nome, [Parameter(Mandatory)][int]$Ano, [string]$Trocas = '', [string]$Grupos = '', [string]$Raiz = 'C:\videos')
$ErrorActionPreference = 'Stop'
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
if ($Nome -notmatch '^\d\d-[a-z0-9-]+$') { throw 'Nome no formato 02-tema, sem acento nem espaco.' }
$tema = ($Nome -replace '^\d\d-', '') -replace '-', '_'; $b = Join-Path $Raiz 'biblioteca'; $json = Join-Path $Raiz "historias\$Nome-tempos.json"
if (-not (Test-Path $json)) { throw "Falta $json. Rode tempos_da_voz.ps1 antes." }
& node "$PSScriptRoot\esqueleto.mjs" $json $b $tema $Ano (Join-Path (Split-Path $PSScriptRoot) 'assets\modelo') "$Trocas" "$Grupos"; if ($LASTEXITCODE) { throw 'nao criei o esqueleto' }
