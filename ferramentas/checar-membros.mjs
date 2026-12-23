#!/usr/bin/env node
// Harness de qualidade, parte 1: braços e mãos atravessando o próprio corpo, a cabeça ou objetos da cena.
// Usa as MESMAS poses do render (src/biblioteca/personagens/poses.ts) e a geometria do Personagem.tsx.
// Uso: node ferramentas/checar-membros.mjs episodios/ep-NN/planta.json episodios/ep-NN/episodio.json
import fs from "node:fs";
import { gestoDe, bracosDe, cotoveloDe, medidasDe, pontoBraco } from "../src/biblioteca/personagens/poses.ts";
import path from "node:path";

const [, , plantaArq, epArq] = process.argv;
const planta = JSON.parse(fs.readFileSync(plantaArq, "utf8"));
void epArq;

const rotX = (a) => [[1, 0, 0], [0, Math.cos(a), -Math.sin(a)], [0, Math.sin(a), Math.cos(a)]];
const rotY = (a) => [[Math.cos(a), 0, Math.sin(a)], [0, 1, 0], [-Math.sin(a), 0, Math.cos(a)]];
const rotZ = (a) => [[Math.cos(a), -Math.sin(a), 0], [Math.sin(a), Math.cos(a), 0], [0, 0, 1]];
const mm = (A, B) => A.map((r) => [0, 1, 2].map((j) => r[0] * B[0][j] + r[1] * B[1][j] + r[2] * B[2][j]));
const mv = (M, v) => M.map((r) => r[0] * v[0] + r[1] * v[1] + r[2] * v[2]);
const euler = ([x, y, z]) => mm(mm(rotX(x), rotY(y)), rotZ(z)); // three.js "XYZ"

const epJson = JSON.parse(fs.readFileSync(epArq && epArq.endsWith(".json") ? epArq : path.join(path.dirname(plantaArq), "episodio.json"), "utf8"));
function medidas(f, id) {
  const m = medidasDe(f, epJson.visual?.[id]?.forma ?? {});
  return { ...m, R: m.R };
}
const dentro = (p, c, r, folga) => { const q = p.map((x, i) => (x - c[i]) / (r[i] * folga)); return q[0] ** 2 + q[1] ** 2 + q[2] ** 2 < 1; };

function basesDe(cen) {
  const base = {}; let pend = [...cen.objetos], g = 0;
  while (pend.length && g++ < 500) {
    const o = pend.shift();
    if (o.sobre && base[o.sobre] === undefined) { pend.push(o); continue; }
    const ap = cen.objetos.find((x) => x.id === o.sobre);
    base[o.id] = o.base ?? (ap ? base[ap.id] + ap.tamanho[2] : 0);
  }
  return base;
}

const achados = [];
for (const c of planta.cenas) {
  const cen = planta.cenarios[c.cenario];
  const bases = basesDe(cen);
  const cam = c.camera.pontos[0].pos;
  c.atores.forEach((a, i) => {
    const f = planta.personagens[a.id];
    const m = medidas(f, a.id);
    const ritmo = epJson.visual?.[a.id]?.forma?.ritmo ?? "firme";
    const sentado = a.pose === "sentado";
    const ate = a.ate ?? a.de;
    const anda = Math.hypot(ate[0] - a.de[0], ate[1] - a.de[1]) > 0.05;
    const alvo = anda ? ate : sentado ? [a.de[0], a.de[1] - 1] : [cam[0], cam[2]];
    const yaw = Math.atan2(alvo[0] - a.de[0], alvo[1] - a.de[1]);
    const cadeira = sentado ? cen.objetos.find((o) => o.id === a.assento) : null;
    const quadrilY = sentado ? (cadeira?.assento ?? 0.45) + 0.05 : m.pernaL;
    const ombroY = m.troncoA * 0.86;
    const pior = {}; let gestoUsado = "";
    for (let t = 0; t <= c.duracao; t += 0.1) {
      const s = t + (i + c.n) * 0.73;
      const passo = anda ? Math.sin(t * 6) * 0.5 : 0;
      let acaoT = a.acao; for (const q of a.sequencia || []) if (t / c.duracao >= q.t) acaoT = q.acao;
      const gesto = gestoDe(acaoT); gestoUsado = gesto;
      const [bE, bD] = bracosDe(gesto, s, passo, 0, ritmo, m.abre);
      const [cE, cD] = cotoveloDe(gesto, s, ritmo);
      [[-1, bE, cE], [1, bD, cD]].forEach(([lado, rot, dobra], k) => {
        const M = euler([rot[0], rot[1], -rot[2]]); // mesmo sinal do Braco no Personagem.tsx
        for (const fr of [0.35, 0.5, 0.65, 0.8, 0.95]) {
          const loc = pontoBraco(M, dobra, m.bracoL, fr);
          const p = [lado * m.ombroX + loc[0], ombroY + loc[1], loc[2]]; // espaço do tronco (origem no quadril)
          const tronco = dentro(p, [0, m.troncoA * 0.42, 0], [m.R * 0.95, m.troncoA * 0.56, m.R * 0.8], 0.97) || dentro(p, [0, m.troncoA * 0.78, 0], [m.R * 0.72, m.troncoA * 0.32, m.R * 0.62], 0.97);
          const cab = dentro(p, [0, m.troncoA + m.cabecaR * 0.86, 0], [m.cabecaR * 1.1, m.cabecaR * 0.98, m.cabecaR * 0.96], 1);
          // espaço do mundo
          const wx = a.de[0] + p[0] * Math.cos(yaw) + p[2] * Math.sin(yaw);
          const wz = a.de[1] - p[0] * Math.sin(yaw) + p[2] * Math.cos(yaw);
          const wy = quadrilY + p[1];
          let obj = null;
          for (const o of cen.objetos) {
            if (["placa", "casa_terrea", "poste"].includes(o.tipo) || o.id === a.assento) continue;
            const r = ((o.rotacao || 0) * Math.PI) / 180;
            const dx = wx - o.centro[0], dz = wz - o.centro[1];
            const lx = dx * Math.cos(r) + dz * Math.sin(r), lz = -dx * Math.sin(r) + dz * Math.cos(r);
            const y0 = bases[o.id], y1 = y0 + o.tamanho[2];
            if (Math.abs(lx) < o.tamanho[0] / 2 - 0.03 && Math.abs(lz) < o.tamanho[1] / 2 - 0.03 && wy > y0 + 0.03 && wy < y1 - 0.03) obj = o.id;
          }
          const lado_ = lado < 0 ? "esq" : "dir";
          for (const [tipo, hit] of [["corpo", tronco && fr > 0.5], ["cabeça", cab && fr > 0.5], ["objeto:" + obj, !!obj && fr > 0.5]]) {
            if (hit) pior[`${lado_} ${tipo}`] = (pior[`${lado_} ${tipo}`] || 0) + 1;
          }
        }
      });
    }
    for (const [k, v] of Object.entries(pior)) achados.push({ cena: c.n, ator: a.id, gesto: gestoUsado, acao: a.acao, k, pct: Math.round((v / (3 * 2 * (c.duracao / 0.1 + 1))) * 100 * 2) });
  });
}
const ruins = achados.filter((x) => x.pct >= 10);
for (const x of ruins) console.log(`  ✗ [cena ${x.cena}] ${x.ator} (${x.gesto}: "${x.acao}") braço ${x.k} em ${Math.min(100, x.pct)}% da cena`);
const gestos = {};
for (const x of ruins) gestos[x.gesto] = (gestos[x.gesto] || 0) + 1;
console.log(ruins.length ? `\nREPROVADO: ${ruins.length} atravessamentos. Por gesto: ${JSON.stringify(gestos)}` : "APROVADO: nenhum braço atravessa corpo, cabeça ou objeto.");
process.exit(ruins.length ? 1 : 0);
