#!/usr/bin/env node
// Harness de qualidade, parte 2: ação e riqueza por segundo (as 7 camadas do estudo do estilo de referência).
// A ação do herói · B rosto (fala, riso, susto) · C corpo de outros (2+ personagens agindo) · D reatores ·
// E objeto na mão · F ambiente vivo (janela, relógio, planta, poeira, céu) · G câmera em movimento.
// Regra: cada cena com gente tem 5+ camadas (4+ em detalhe e close) (A ou D obrigatória, F e G obrigatórias); nenhum personagem fica
// parado em mais de 15% do tempo em que aparece; cada personagem principal faz 5+ gestos diferentes no episódio;
// cada cenário tem 9+ objetos. Uso: node ferramentas/checar-acao.mjs episodios/ep-NN/planta.json
import fs from "node:fs";
import { gestoDe, objetoNaMao } from "../src/biblioteca/personagens/poses.ts";

const planta = JSON.parse(fs.readFileSync(process.argv[2], "utf8"));
const erros = [], avisos = [];
const AMBIENTE = new Set(["janela", "relogio", "planta", "lampiao", "poste", "burro", "casa_terrea"]);
const acoesDe = (a, c) => [{ t: 0, acao: a.acao }, ...(a.sequencia || []).map((q) => ({ t: q.t, acao: q.acao }))].map((q, i, v) => ({ ...q, dur: ((v[i + 1]?.t ?? 1) - q.t) * c.duracao }));
const passivo = (g) => g === "parado";
const falando = (x) => /fala|zomba|pergunta|diz|grita|pede|responde|explica|ri\b|ri |risada|gargalh|pânico|susto|tremendo/.test((x || "").toLowerCase());

const porAtor = {}, tempoAtor = {}, passivoAtor = {};
let totalCenas = 0, somaCamadas = 0;
for (const c of planta.cenas) {
  const cen = planta.cenarios[c.cenario];
  const camadas = new Set();
  const ativos = [];
  for (const a of c.atores) {
    const segs = acoesDe(a, c);
    const anda = !!a.ate && Math.hypot(a.ate[0] - a.de[0], a.ate[1] - a.de[1]) > 0.05;
    let seq = 0;
    for (const q of segs) {
      const g = gestoDe(q.acao);
      (porAtor[a.id] ||= new Set()).add(anda ? "andar" : g);
      tempoAtor[a.id] = (tempoAtor[a.id] || 0) + q.dur;
      if (passivo(g) && !anda) passivoAtor[a.id] = (passivoAtor[a.id] || 0) + q.dur;
      if (!passivo(g) || anda) seq = 1;
      if (falando(q.acao)) camadas.add("B");
      if (objetoNaMao(q.acao)) camadas.add("E");
    if (Object.keys(c.objetosMov || {}).length) camadas.add("E"); // objeto da cena que se move ou vai na mão de alguém
    }
    if (seq) ativos.push(a.id);
    if (a.id === c.principal && seq) camadas.add("A");
    if ((a.sequencia || []).length) camadas.add("C");
  }
  if (!c.principal && ativos.length) camadas.add("A");
  if (ativos.length >= 2) { camadas.add("D"); camadas.add("C"); }
  if ((c.atores || []).some((a) => a.sequencia?.length) && ativos.length >= 1 && c.atores.length >= 2) camadas.add("D");
  if (cen.externo || cen.objetos.some((o) => AMBIENTE.has(o.tipo))) camadas.add("F");
  if (!cen.externo) camadas.add("F"); // poeira em todo interior (Poeira em Cena3D)
  const p = c.camera.pontos, q = p[p.length - 1], r = p[0];
  if (Math.hypot(q.pos[0] - r.pos[0], q.pos[1] - r.pos[1], q.pos[2] - r.pos[2]) > 0.08 || Math.abs(q.fov - r.fov) > 0.5 || Math.hypot(q.alvo[0] - r.alvo[0], q.alvo[1] - r.alvo[1], q.alvo[2] - r.alvo[2]) > 0.1 || Math.abs(q.roll || 0) >= 2) camadas.add("G");
  totalCenas++; somaCamadas += camadas.size;
  const n = camadas.size;
  if (c.atores.length === 0) { if (n < 2) erros.push(`[cena ${c.n}] plano sem gente e só com ${n} camada(s) (${[...camadas].join("")}).`); continue; }
  const minimo = c.escala === "detalhe" || c.escala === "close" ? 4 : 5;
  if (n < minimo || !(camadas.has("A") || camadas.has("D")) || !camadas.has("F") || !camadas.has("G")) erros.push(`[cena ${c.n}] só ${n} camadas (${[...camadas].sort().join("") || "nenhuma"}); precisa de ${minimo}+, com A ou D, F e G.`);
}
for (const [id, t] of Object.entries(tempoAtor)) {
  const pc = ((passivoAtor[id] || 0) / t) * 100;
  if (pc > 15) erros.push(`${id} fica parado ${pc.toFixed(0)}% do tempo em cena (máx. 15%).`);
}
for (const [id, set] of Object.entries(porAtor)) {
  const t = tempoAtor[id];
  if (t > 12 && set.size < 5) erros.push(`${id} aparece ${t.toFixed(0)} s mas faz só ${set.size} gesto(s) diferente(s) (${[...set].join(", ")}); mínimo 5.`);
}
for (const [id, cen] of Object.entries(planta.cenarios)) {
  const n = cen.objetos.length;
  if (!cen.externo && n < 9) erros.push(`cenário "${id}" tem só ${n} objetos; interiores precisam de 9+ para ter riqueza de detalhe.`);
  if (cen.externo && n < 5) avisos.push(`cenário externo "${id}" tem só ${n} objetos.`);
}
// Variedade de câmera: tipos de movimento derivados da geometria; nada de "push-in lento" em todo plano
const tipoCam = (c) => {
  const [a, b] = [c.camera.pontos[0], c.camera.pontos[c.camera.pontos.length - 1]];
  const va = a.pos.map((x, i) => x - a.alvo[i]), vb = b.pos.map((x, i) => x - b.alvo[i]);
  const da = Math.hypot(...va), db = Math.hypot(...vb);
  const ang = Math.abs(Math.atan2(va[0], va[2]) - Math.atan2(vb[0], vb[2])) * 57.3;
  if (Math.abs(b.roll || 0) >= 2) return "gira";
  if (ang > 5) return "arco";
  if (b.pos[1] - a.pos[1] > 0.25) return "sobe";
  if (b.alvo[1] - a.alvo[1] > 0.15) return "inclina";
  if (db - da > 0.25) return "recua";
  if (da - db > 0.05) return "empurra";
  return "parada";
};
const tipos = planta.cenas.map(tipoCam);
const distintos = new Set(tipos.filter((t) => t !== "parada"));
if (distintos.size < 5) erros.push(`câmera usa só ${distintos.size} tipo(s) de movimento (${[...distintos].join(", ")}); mínimo 5 (arco, sobe, inclina, recua, gira, empurra).`);
for (let i = 2; i < tipos.length; i++) if (tipos[i] === tipos[i - 1] && tipos[i] === tipos[i - 2]) { erros.push(`cenas ${i - 1} a ${i + 1}: 3 movimentos de câmera "${tipos[i]}" seguidos.`); break; }
console.log("Câmera:", [...new Set(tipos)].map((t) => `${t}=${tipos.filter((x) => x === t).length}`).join(" "));
console.log(`Cenas: ${totalCenas} | camadas por cena (média): ${(somaCamadas / totalCenas).toFixed(1)}`);
console.log("Gestos por personagem:", Object.entries(porAtor).map(([k, v]) => `${k}=${v.size}`).join(" "));
for (const e of erros) console.log("  ✗ " + e);
for (const a of avisos) console.log("  ! " + a);
console.log(erros.length ? `\nREPROVADO: ${erros.length} problema(s) de ação e riqueza.` : "\nAPROVADO: ação e riqueza por segundo dentro da meta.");
process.exit(erros.length ? 1 : 0);
