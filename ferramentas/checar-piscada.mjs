#!/usr/bin/env node
// Checagem de piscada: toda mudança brusca de imagem precisa cair num corte planejado da planta.
// Mudança fora de corte = piscada (quadro quebrado) e o trecho precisa ser renderizado de novo.
// Uso: node ferramentas/checar-piscada.mjs ep-10 out/ep-10-mudo.mp4
import fs from "node:fs";
import { spawnSync } from "node:child_process";

const [, , id, video] = process.argv;
const planta = JSON.parse(fs.readFileSync(`episodios/${id}/planta.json`, "utf8"));
const ep = JSON.parse(fs.readFileSync(`episodios/${id}/episodio.json`, "utf8"));
const fps = ep.fps;
let q = 0;
const cortes = [];
for (const c of planta.cenas) { cortes.push(q / fps); q += Math.round(c.duracao * fps); }
// o showinfo escreve no stderr; spawnSync devolve os dois fluxos
const r = spawnSync("ffmpeg", ["-hide_banner", "-i", video, "-vf", "select='gt(scene,0.35)',showinfo", "-f", "null", "-"], { encoding: "utf8", maxBuffer: 1 << 26 });
const err = (r.stderr || "") + (r.stdout || "");
const tempos = [...err.matchAll(/pts_time:([\d.]+)/g)].map((m) => Number(m[1]));
const tol = 0.5; // transições (wipe, íris, glitch) duram até ~0,5 s depois do corte
const fora = tempos.filter((t) => !cortes.some((c) => t >= c - 2 / fps && t <= c + tol));
console.log(`${tempos.length} mudanças bruscas, ${cortes.length} cortes planejados.`);
if (fora.length) { console.log("PISCADAS fora de corte em (s): " + fora.map((t) => t.toFixed(2)).join(", ")); process.exit(1); }
console.log("APROVADO: nenhuma piscada fora dos cortes.");
