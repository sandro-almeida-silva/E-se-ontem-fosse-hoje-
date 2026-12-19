#!/usr/bin/env node
// Checa o rodízio da skill (seção 0) e a semelhança com episódios anteriores do mesmo canal,
// antes de produzir. Política do YouTube desde 16/07/2026: vídeo genérico, repetitivo ou feito em série
// com template perde monetização. Identidade fixa (estilo, voz, bordão) pode; episódio parecido com o anterior, não.
// Uso: node ferramentas/checar-variacao.mjs <n do episódio novo>
// O episódio novo precisa estar no registro e ter episodios/ep-NN/roteiro.txt.
import fs from "node:fs";

const n = Number(process.argv[2]);
const reg = JSON.parse(fs.readFileSync("episodios/registro.json", "utf8")).episodios;
const novo = reg.find((e) => e.n === n);
if (!novo) { console.error(`Episódio ${n} não está em episodios/registro.json.`); process.exit(2); }
const doCanal = reg.filter((e) => e.canal === novo.canal && e.n < n).sort((a, b) => a.n - b.n);
const ult = (k) => doCanal.slice(-k);
const erros = [], avisos = [];
const igual = (a, b) => a != null && b != null && String(a).toLowerCase() === String(b).toLowerCase();

// Rodízio
const ant = ult(1)[0];
const dois = ult(2);
if (dois.length === 2 && dois.every((e) => igual(e.estrutura, novo.estrutura))) erros.push(`estrutura ${novo.estrutura} seria a 3ª seguida.`);
for (const campo of ["gancho", "ameaca", "padraoTitulo", "tema"]) if (ant && igual(ant[campo], novo[campo])) erros.push(`${campo} igual ao episódio ${ant.n} ("${novo[campo]}").`);
if (ant && (novo.cenarios || []).some((c) => (ant.cenarios || []).some((d) => igual(c, d)))) erros.push(`cenário repetido do episódio ${ant.n}.`);
if (igual(novo.aberturaRevelacao, "Sabe por quê?") && ult(2).some((e) => igual(e.aberturaRevelacao, "Sabe por quê?"))) erros.push(`"Sabe por quê?" no máximo 1 a cada 3 episódios.`);
const faltando = ["estrutura", "gancho", "heroi", "ameaca", "aberturaRevelacao", "padraoTitulo"].filter((k) => novo[k] == null);
if (faltando.length) erros.push(`registro do episódio novo incompleto: ${faltando.join(", ")}.`);
const semDados = ult(3).filter((e) => e.estrutura == null).map((e) => e.n);
if (semDados.length) avisos.push(`episódios ${semDados.join(", ")} sem estrutura registrada: o rodízio não pôde ser conferido contra eles.`);

// Semelhança de texto (trigramas de palavras) com os últimos 10 roteiros que existirem
const tri = (t) => { const w = t.toLowerCase().normalize("NFD").replace(/[\u0300-\u036f]/g, "").replace(/[^a-z0-9 ]/g, " ").split(/\s+/).filter(Boolean); const s = new Set(); for (let i = 0; i + 2 < w.length; i++) s.add(w.slice(i, i + 3).join(" ")); return s; };
const ler = (k) => { const p = `episodios/ep-${String(k).padStart(2, "0")}/roteiro.txt`; return fs.existsSync(p) ? fs.readFileSync(p, "utf8") : null; };
const txt = ler(n);
if (!txt) erros.push(`falta episodios/ep-${String(n).padStart(2, "0")}/roteiro.txt.`);
else {
  const a = tri(txt.replace(/Se ontem fosse hoje,?/gi, "")); // o bordão é identidade fixa, não conta
  for (const e of ult(10)) {
    const t = ler(e.n); if (!t) continue;
    const b = tri(t.replace(/Se ontem fosse hoje,?/gi, ""));
    const inter = [...a].filter((x) => b.has(x)).length;
    const j = inter / Math.max(1, Math.min(a.size, b.size));
    if (j > 0.12) erros.push(`roteiro ${Math.round(j * 100)}% parecido com o episódio ${e.n} (máx 12% de trigramas em comum).`);
  }
}

console.log(`Variação do episódio ${n} (${novo.canal}) contra ${doCanal.length} anteriores`);
erros.forEach((e) => console.log("  ✗ " + e));
avisos.forEach((a) => console.log("  ! " + a));
console.log(erros.length ? "\nREPROVADO: mude o que está marcado antes de produzir." : "\nAPROVADO no rodízio e na semelhança.");
process.exit(erros.length ? 1 : 0);
