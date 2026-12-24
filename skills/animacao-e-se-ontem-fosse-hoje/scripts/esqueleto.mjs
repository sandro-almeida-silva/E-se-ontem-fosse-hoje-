// Usado por nova_historia.ps1.
import fs from 'fs'; import path from 'path'; import { execFileSync } from 'child_process';
const [, , json, bib, tema, ano, modelo, trocas, gruposDados] = process.argv; const j = JSON.parse(fs.readFileSync(json, 'utf8')), P = j.palavras;
const fala = t => t.replace(/[.,;:!?]/g, '').length, para = n => /[.,;:!?]$/.test(P[n].palavra);
const tirada = new Set(trocas.split(',').filter(x => x.endsWith('=-')).map(x => +x.split('=')[0] - 1));   // palavra que a legenda junta com a anterior
// legenda: ate 3 palavras, sem atravessar pontuacao nem pausa, e curta o bastante para caber na largura
let grupos = gruposDados; if (!grupos) { const g = []; let q = 0, vis = 0, letras = 0; P.forEach((w, n) => { const cola = tirada.has(n), nova = q && !cola && (vis >= 3 || letras + fala(w.palavra) > 15 || para(n - 1) || w.inicio - P[n - 1].fim > .25); if (nova) { g.push(q); q = vis = letras = 0; } q++; if (!cola) { vis++; letras += fala(w.palavra); } }); g.push(q); grupos = g.join(','); }
const cenas = path.join(bib, 'cenas'), cab = path.join(cenas, `${tema}_tempos.h`);
console.log('Legendas: ' + execFileSync('node', [path.join(bib, 'ferramentas', 'tempos.mjs'), json, cab, grupos, trocas], { encoding: 'utf8' }).trim());
// cena nova a cada pontuacao, desde que a anterior ja tenha 1,6 s; nenhuma sobra curta no fim
const fim = Math.ceil((j.duracao + 1) * 24) / 24, ini = [0]; P.forEach((w, n) => { if (n && para(n - 1) && w.inicio - P[ini.at(-1)].inicio >= 1.6 && fim - w.inicio >= 1.6) ini.push(n); });
const texto = k => P.slice(ini[k], ini[k + 1] ?? P.length).map(w => w.palavra).join(' '), dur = k => (P[ini[k + 1]]?.inicio ?? fim) - (k ? P[ini[k]].inicio : 0);
const ascii = s => s.normalize('NFD').replace(/[\u0300-\u036f]/g, '');
const zoom = (z, k) => Math.max(1.24, z * Math.exp(.05 * dur(k) + .08)).toFixed(2);   // cena longa anda mais, senao a camera parece parada
const linhas = ini.map((n, k) => `    // ${k + 1}. ${ascii(texto(k))}  (${dur(k).toFixed(1)} s)\n    v.push_back({${n + 1}, ${k % 2 ? `cam(540, 900, ${zoom(1.06, k)}, ${(dur(k) * .92).toFixed(2)}, ${(dur(k) * .92).toFixed(2)}, 540, 940, 1.06, -.055)` : `cam(540, 940, 1.05, ${(dur(k) * .92).toFixed(2)}, ${(dur(k) * .92).toFixed(2)}, 540, 880, ${zoom(1.05, k)}, .055)`}, [](double t, Quadro q) { provisoria(t, q, ${k + 1}); }});`).join('\n');
const troca = s => s.replaceAll('@TEMA@', tema).replaceAll('@ANO@', ano).replaceAll('@FIM@', fim.toFixed(4)).replace('    //@CENAS@', () => linhas).replaceAll('@PALAVRAS@', ini.map(n => n + 1).join(', '));
for (const [de, nome] of [['historia.cpp', `${tema}.cpp`], ['historia_som.cpp', `${tema}_som.cpp`]]) { const f = path.join(cenas, nome); if (fs.existsSync(f)) { console.log(`Mantido, ja existia: ${f}`); continue; } fs.writeFileSync(f, troca(fs.readFileSync(path.join(modelo, de), 'utf8'))); console.log(`Criado: ${f}`); }
console.log(`${ini.length} cenas, ${fim.toFixed(2)} s. Duracoes: ${ini.map((_, k) => dur(k).toFixed(1)).join(' ')}`); const longas = ini.map((_, k) => k + 1).filter(k => dur(k - 1) > 4); if (longas.length) console.log(`Passam de 4 s, considere dividir numa palavra forte: ${longas.join(', ')}`);
