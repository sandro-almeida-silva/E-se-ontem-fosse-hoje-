#!/usr/bin/env python3
"""Mixagem final com efeitos sonoros: voz + trilha (ducking sob a voz) + efeitos + vídeo mudo.

Master em -14 LUFS e pico real até -1 dBTP, como o mixar.sh. A lista de efeitos fica em
episodios/ep-NN/sfx.json: {"pasta": "...", "efeitos": [{"arquivo", "t", "vol", "dur"?, "fade"?}]}
  t    = segundo do vídeo em que o efeito começa (casar com o tempo da palavra em episodio.json)
  vol  = ganho linear (1 = nível original)
  dur  = corta o efeito nessa duração (opcional); fade = fade-out final em s (opcional, padrão 0,3)

Uso: python3 ferramentas/mixar-sfx.py video_mudo.mp4 narracao.mp3 trilha.mp3 sfx.json saida.mp4 [trilha_db]
"""
import json, os, subprocess, sys

video, voz, trilha, sfx_json, saida = sys.argv[1:6]
trilha_db = float(sys.argv[6]) if len(sys.argv) > 6 else -7.0
cfg = json.load(open(sfx_json, encoding="utf-8"))
pasta = cfg.get("pasta", "")

dur_video = float(subprocess.check_output(
    ["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", video]).decode().strip())

args = ["ffmpeg", "-y", "-hide_banner", "-loglevel", "error", "-i", video, "-i", voz, "-stream_loop", "-1", "-i", trilha]
filtros, rotulos = [], []
for k, e in enumerate(cfg["efeitos"]):
    args += ["-i", os.path.join(pasta, e["arquivo"])]
    idx = 3 + k
    cadeia = []
    if e.get("dur"):
        fade = e.get("fade", 0.3)
        cadeia.append(f"atrim=0:{e['dur']}")
        cadeia.append(f"afade=t=out:st={max(0, e['dur'] - fade)}:d={fade}")
    cadeia.append(f"volume={e.get('vol', 1.0)}")
    ms = int(round(e["t"] * 1000))
    cadeia.append(f"adelay={ms}|{ms}")
    filtros.append(f"[{idx}:a]aformat=channel_layouts=stereo:sample_rates=44100," + ",".join(cadeia) + f"[s{k}]")
    rotulos.append(f"[s{k}]")

fade_ini = max(0, dur_video - 2.0)
filtros.append(f"[2:a]aformat=channel_layouts=stereo:sample_rates=44100,atrim=0:{dur_video},volume={trilha_db}dB,"
               f"afade=t=out:st={fade_ini}:d=2[bg]")
filtros.append("[1:a]aformat=channel_layouts=stereo:sample_rates=44100,asplit=2[v][vk]")
filtros.append("[bg][vk]sidechaincompress=threshold=0.03:ratio=6:attack=60:release=450[duck]")
n = 2 + len(rotulos)
filtros.append("[v][duck]" + "".join(rotulos) + f"amix=inputs={n}:duration=longest:normalize=0,"
               f"atrim=0:{dur_video},LOUDNORM[a]")
grafo = ";".join(filtros)

# Loudnorm em duas passadas (uma passada só deu -15 LUFS e pico de -0,7 dBTP no teste do ep. 11).
med = subprocess.run([("info" if a == "error" else a) for a in args] + ["-filter_complex", grafo.replace("LOUDNORM", "loudnorm=I=-14:TP=-1.5:LRA=9:print_format=json"),
                             "-map", "[a]", "-f", "null", "-"], capture_output=True, text=True, check=True).stderr
m = json.loads(med[med.rindex("{"):med.rindex("}") + 1])
ln = (f"loudnorm=I=-14:TP=-1.5:LRA=9:measured_I={m['input_i']}:measured_TP={m['input_tp']}:"
      f"measured_LRA={m['input_lra']}:measured_thresh={m['input_thresh']}:offset={m['target_offset']}:linear=true")
subprocess.run(args + ["-filter_complex", grafo.replace("LOUDNORM", ln), "-map", "0:v", "-map", "[a]", "-c:v", "copy",
                       "-c:a", "aac", "-b:a", "192k", "-ar", "48000", saida], check=True)
print("mixado:", saida)
