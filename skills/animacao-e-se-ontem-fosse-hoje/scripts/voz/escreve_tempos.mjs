// Junta o alinhamento com os silencios da voz e grava NN-tema-tempos.json e .md.
// uso: node escreve_tempos.mjs <pasta de trabalho> <NN-tema-narracao.txt> <duracao em segundos>
import fs from 'fs'; import path from 'path';
const [, , pasta, narr, durT] = process.argv, dur = +durT, base = path.basename(narr).replace(/-narracao\.txt$/, ''), dir = path.dirname(narr);
const texto = fs.readFileSync(narr, 'utf8').replace(/^\uFEFF/, '').trim().split(/\s+/);
const w = fs.readFileSync(path.join(pasta, 'alinhado.txt'), 'utf8').trim().split(/\s+/).map(x => { const k = x.lastIndexOf('@'); return { i: +x.slice(k + 1) }; });
if (w.length !== texto.length) { console.error(`o alinhamento tem ${w.length} palavras e a narracao ${texto.length}`); process.exit(1); }
const sil = fs.readFileSync(path.join(pasta, 'silencios.txt'), 'utf8'), pega = n => [...sil.matchAll(new RegExp(`silence_${n}: (-?[\\d.]+)`, 'g'))].map(m => +m[1]), fins = pega('end'), S = pega('start').map((a, k) => [Math.max(0, a), fins[k] ?? dur]);
w.forEach((x, k) => { if (x.i < 0) x.i = ((w[k - 1]?.i ?? 0) + (w.slice(k + 1).find(y => y.i >= 0)?.i ?? dur)) / 2; });   // palavra que a guia nao marcou: no meio das vizinhas
for (const x of w) for (const [a, b] of S) if (x.i >= a - .04 && x.i < b) x.i = b;                                       // ninguem comeca a falar no silencio
const fimFala = S.length && S.at(-1)[1] >= dur - .15 ? S.at(-1)[0] : dur;
w.forEach((x, k) => { const prox = w[k + 1]?.i ?? fimFala; x.f = prox; for (const [a, b] of S) if (a > x.i + .08 && b <= prox + .01 && b - a > .15) x.f = Math.min(x.f, a); });
const ruins = w.map((x, k) => ({ ...x, k })).filter(x => x.f - x.i < .03); if (ruins.length) console.log('CONFERIR:', ruins.map(x => `${x.k + 1} ${texto[x.k]} (${x.i.toFixed(2)})`).join(', '));
const n = v => v.toFixed(2).replace('.', ','), audio = `${base}-voz.mp3`;
fs.writeFileSync(path.join(dir, `${base}-tempos.json`), JSON.stringify({ audio, duracao: +dur.toFixed(2), palavras: w.map((x, k) => ({ n: k + 1, palavra: texto[k], inicio: +x.i.toFixed(2), fim: +x.f.toFixed(2) })) }, null, 1));
fs.writeFileSync(path.join(dir, `${base}-tempos.md`), `# ${base}: segundo de cada palavra\n\nÁudio: [${audio}](${audio}), ${n(dur)} s, ${w.length} palavras. Tempos medidos no próprio computador.\n\n| # | Palavra | Início (s) | Fim (s) |\n|---|---|---|---|\n${w.map((x, k) => `| ${k + 1} | ${texto[k]} | ${n(x.i)} | ${n(x.f)} |`).join('\n')}\n`);
console.log(`${w.length} palavras, ${dur.toFixed(2)} s: ${base}-tempos.json e .md`);
