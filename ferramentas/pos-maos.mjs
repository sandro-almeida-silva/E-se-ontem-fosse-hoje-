#!/usr/bin/env node
// Posição no mundo da mão direita (a que segura o objeto) de cada ator em cada cena, no meio da cena.
// Usada pelo gerador de planta para apontar a câmera nas mãos de verdade (mesmas poses do render).
// Uso: node ferramentas/pos-maos.mjs episodios/ep-NN/planta.json > maos.json
import fs from "node:fs";
import { gestoDe, bracosDe, cotoveloDe, medidasDe, pontoBraco } from "../src/biblioteca/personagens/poses.ts";
import path from "node:path";
const planta = JSON.parse(fs.readFileSync(process.argv[2], "utf8"));
const rotX = (a) => [[1, 0, 0], [0, Math.cos(a), -Math.sin(a)], [0, Math.sin(a), Math.cos(a)]];
const rotY = (a) => [[Math.cos(a), 0, Math.sin(a)], [0, 1, 0], [-Math.sin(a), 0, Math.cos(a)]];
const rotZ = (a) => [[Math.cos(a), -Math.sin(a), 0], [Math.sin(a), Math.cos(a), 0], [0, 0, 1]];
const mm = (A, B) => A.map((r) => [0, 1, 2].map((j) => r[0] * B[0][j] + r[1] * B[1][j] + r[2] * B[2][j]));
const mv = (M, v) => M.map((r) => r[0] * v[0] + r[1] * v[1] + r[2] * v[2]);
const epJson = JSON.parse(fs.readFileSync(path.join(path.dirname(process.argv[2]), "episodio.json"), "utf8"));
const out = {};
for (const c of planta.cenas) {
  for (const a of c.atores) {
    const f = planta.personagens[a.id];
    const forma = epJson.visual?.[a.id]?.forma ?? {};
    const M0 = medidasDe(f, forma);
    const { troncoA, bracoL, pernaL } = M0;
    const sent = a.pose === "sentado";
    const cad = sent ? planta.cenarios[c.cenario].objetos.find((o) => o.id === a.assento) : null;
    const quadrilY = sent ? (cad?.assento ?? 0.45) + 0.05 : pernaL;
    const cam = c.camera.pontos[0].pos;
    const alvo = sent ? [a.de[0], a.de[1] - 1] : [cam[0], cam[2]];
    const yaw = Math.atan2(alvo[0] - a.de[0], alvo[1] - a.de[1]);
    const t = c.duracao * 0.5;
    let acao = a.acao; for (const q of a.sequencia || []) if (0.5 >= q.t) acao = q.acao;
    const sT = t + (c.atores.indexOf(a) + c.n) * 0.73;
    const g = gestoDe(acao), ritmo = forma.ritmo ?? "firme";
    const [, bD] = bracosDe(g, sT, 0, 0, ritmo, M0.abre);
    const [, cD] = cotoveloDe(g, sT, ritmo);
    const M = mm(mm(rotX(bD[0]), rotY(bD[1])), rotZ(-bD[2]));
    const l = pontoBraco(M, cD, bracoL, 0.95);
    const p = [M0.ombroX + l[0], troncoA * 0.86 + l[1], l[2]];
    const wx = a.de[0] + p[0] * Math.cos(yaw) + p[2] * Math.sin(yaw);
    const wz = a.de[1] - p[0] * Math.sin(yaw) + p[2] * Math.cos(yaw);
    (out[c.n] ||= {})[a.id] = [+wx.toFixed(3), +(quadrilY + p[1]).toFixed(3), +wz.toFixed(3)];
  }
}
console.log(JSON.stringify(out));
