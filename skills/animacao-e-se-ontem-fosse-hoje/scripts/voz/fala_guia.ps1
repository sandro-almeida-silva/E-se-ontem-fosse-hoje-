# Fala cada frase com uma voz do Windows em portugues e anota em que instante ela comeca cada palavra.
# Essa fala serve so de guia para achar as palavras na voz gravada; nao entra no video.
# uso: fala_guia.ps1 -Pasta <pasta com frases.txt, uma frase por linha, em UTF-8>
param([Parameter(Mandatory)][string]$Pasta)
$ErrorActionPreference = 'Stop'; Add-Type -AssemblyName System.Speech
$inv = [Globalization.CultureInfo]::InvariantCulture; $marcas = @(); $i = 0
$voz = (New-Object System.Speech.Synthesis.SpeechSynthesizer).GetInstalledVoices() | Where-Object { $_.Enabled -and $_.VoiceInfo.Culture.Name -like 'pt*' } | Sort-Object { $_.VoiceInfo.Culture.Name -ne 'pt-BR' } | Select-Object -First 1
if (-not $voz) { throw 'Nenhuma voz em portugues instalada no Windows (Configuracoes, Hora e idioma, Fala).' }
foreach ($frase in [IO.File]::ReadAllLines("$Pasta\frases.txt", [Text.Encoding]::UTF8)) {
    $s = New-Object System.Speech.Synthesis.SpeechSynthesizer; $s.SelectVoice($voz.VoiceInfo.Name)
    $f = New-Object System.Speech.AudioFormat.SpeechAudioFormatInfo(16000, [System.Speech.AudioFormat.AudioBitsPerSample]::Sixteen, [System.Speech.AudioFormat.AudioChannel]::Mono)
    $s.SetOutputToWaveFile("$Pasta\guia$i.wav", $f); Register-ObjectEvent $s SpeakProgress -SourceIdentifier "g$i" | Out-Null
    $s.Speak($frase); Start-Sleep -Milliseconds 60
    $ev = Get-Event -SourceIdentifier "g$i" -ErrorAction SilentlyContinue
    $marcas += ($ev | ForEach-Object { '{0}@{1}' -f $_.SourceEventArgs.CharacterPosition, $_.SourceEventArgs.AudioPosition.TotalSeconds.ToString('0.000', $inv) }) -join ' '
    Unregister-Event "g$i"; Get-Event | Remove-Event; $s.Dispose(); $i++
}
[IO.File]::WriteAllLines("$Pasta\marcas.txt", $marcas)
