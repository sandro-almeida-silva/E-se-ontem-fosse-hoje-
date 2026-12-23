// Testes do validador: cada erro que já apareceu num episódio vira um caso aqui, para nunca voltar.
import { test } from "node:test";
import assert from "node:assert/strict";
import { spawnSync } from "node:child_process";
import fs from "node:fs";
import os from "node:os";
import path from "node:path";

const base = () => JSON.parse(fs.readFileSync(new URL("./fixtures/planta-ep10.json", import.meta.url), "utf8"));
const roda = (planta) => {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), "planta-"));
  const arq = path.join(dir, "planta.json");
  fs.writeFileSync(arq, JSON.stringify(planta));
  const r = spawnSync("node", ["ferramentas/validar-planta.mjs", arq, dir], { encoding: "utf8" });
  return { ok: r.status === 0, saida: r.stdout };
};

// fixture do ep. 10: cenas 9 e 17 com a caminhada invertida (andavam de costas para a câmera, pego pela checagem de 23/12)
test("planta do ep. 10 aprovada", () => assert.equal(roda(base()).ok, true));

test("objeto dentro da parede (ep. 1: geladeira na parede)", () => {
  const p = base();
  p.cenarios.laticinio.objetos.find((o) => o.id === "tanque").centro = [0, -2.9];
  const r = roda(p);
  assert.equal(r.ok, false);
  assert.match(r.saida, /sai dos limites/);
});

test("personagem atravessando objeto", () => {
  const p = base();
  p.cenas[0].atores[0].de = [0.3, -2.6];
  assert.match(roda(p).saida, /atravessa "tanque"/);
});

test("sentado de verdade (ep. 2: agachados no chão)", () => {
  const p = base();
  const c = p.cenas.find((x) => x.atores.some((a) => a.pose === "sentado"));
  c.atores[0].de = [1.5, 1.5];
  assert.match(roda(p).saida, /sentado fora da cadeira/);
});

test("câmera rápida (ep. 8: sem movimentos acelerados)", () => {
  const p = base();
  p.cenas[0].duracao = 0.1; // 20 cm em 0,1 s
  assert.match(roda(p).saida, /câmera rápida demais/);
});

test("corpo tapando o foco do detalhe (ep. 10)", () => {
  const p = base();
  const c = p.cenas[1];
  c.camera.pontos.forEach((q) => { q.pos = [0.55, 1.3, -1.2]; });
  assert.match(roda(p).saida, /entre a câmera e "garrafa_tanque"/);
});

test("HUD sobre a legenda", () => {
  const p = base();
  p.cenas[0].hud[0].caixa = [0.1, 0.6, 0.6, 0.7];
  assert.match(roda(p).saida, /invade a faixa da legenda/);
});

// ep. 12 (Sandro, 22/12: "não estão bem enquadrados"): a cabeça real é bem mais larga que o tronco
const elenco = () => JSON.parse(fs.readFileSync(new URL("./fixtures/planta-elenco12.json", import.meta.url), "utf8"));
// Davi parava bem na frente da Zefa na cena 1 (teste de 23/12); a versão aprovada para ele mais ao lado
// e as câmeras de 3 pontos (paravam no meio) viram um movimento só
const elencoOk = () => { const p = elenco(); p.cenas[0].atores.find((a) => a.id === "davi").ate = [1.35, -1.0]; for (const c of p.cenas) { const q = c.camera.pontos; if (q.length > 2) c.camera.pontos = [q[0], q.at(-1)]; } return p; };
// tutorial de referência (Sandro, 23/12): câmera que para e recomeça é tranco
test("câmera com tranco (para no meio e anda de novo)", () => {
  assert.match(roda(elenco()).saida, /câmera dá tranco/);
});
test("elenco do ep. 12 aprovado", () => assert.equal(roda(elencoOk()).ok, true));

// Sandro, 23/12: "evitar ficar um na frente do outro considerando o ângulo da câmera"
test("um personagem na frente do outro (ep. 12: Davi tapando a Zefa)", () => {
  assert.match(roda(elenco()).saida, /"davi" fica na frente de "zefa"/);
});
test("sobre o ombro proposital não reprova", () => {
  const p = elenco(); p.cenas[0].sobreOmbro = ["zefa"];
  assert.doesNotMatch(roda(p).saida, /fica na frente de "zefa"/);
});

// Sandro, 23/12: "eles parecem tudo bravo e a cena não pede isso"
const comRegras = () => { const p = elencoOk(); p.regrasDeCena = 2; const ex = ["simpatica", "alegre", "curiosa", "calma", "surpresa", "orgulhosa"];
  p.cenas.forEach((c, i) => { c.humor = "leve"; for (const a of c.atores) { a.expressao = ex[i % ex.length]; a.olhar = "camera"; } }); return p; };
test("regras de rosto: sempre a mesma cara reprova", () => {
  const p = comRegras(); for (const c of p.cenas) for (const a of c.atores) a.expressao = "simpatica";
  assert.match(roda(p).saida, /Mínimo 4: o rosto precisa contar a história/);
});
test("regras de rosto: tudo declarado aprova", () => assert.equal(roda(comRegras()).ok, true));
test("regras de rosto: personagem sem expressão", () => {
  const p = comRegras(); delete p.cenas[0].atores[0].expressao;
  assert.match(roda(p).saida, /visível sem "expressao"/);
});
test("regras de rosto: brava fora de conflito", () => {
  const p = comRegras(); p.cenas[0].atores[0].sequencia = [{ t: 0.5, acao: "fala", expressao: "brava" }];
  assert.match(roda(p).saida, /brava numa cena de humor "leve"/);
});
test("regras de rosto: cena sem humor", () => {
  const p = comRegras(); delete p.cenas[1].humor;
  assert.match(roda(p).saida, /cena sem "humor"/);
});

test("cabeça cortada na borda em plano de dois (ep. 12: Davi sem metade da cabeça)", () => {
  const p = elenco();
  for (const q of p.cenas[0].camera.pontos) { q.pos = [0.15, 1.05, -4.0]; q.alvo = [0, 0.95, -1.8]; }
  assert.match(roda(p).saida, /"davi" cortado na borda/);
});

test("close com a cabeça estourando a largura do 9:16 (ep. 12: golpista)", () => {
  const p = elenco();
  for (const q of p.cenas[2].camera.pontos) { q.pos = [0.45, 1.3, -1.9]; q.alvo = [0.45, 1.15, -0.98]; q.fov = 40; }
  assert.match(roda(p).saida, /a cabeça ocupa \d+% da largura/);
});

test("principal andando de costas para a câmera (ep. 12: Davi entrando de costas)", () => {
  const p = elenco();
  const c = p.cenas[1];
  c.atores = [{ id: "davi", de: [0, -3.0], ate: [0, -1.5], acao: "anda" }];
  c.principal = "davi"; c.visiveis = ["davi"]; c.objetosMov = {};
  c.camera.pontos = [{ t: 0, pos: [0, 1.6, -5.5], alvo: [0, 1, -2], fov: 50 }, { t: 1, pos: [0, 1.6, -5.4], alvo: [0, 1, -2], fov: 50 }];
  assert.match(roda(p).saida, /anda de costas/);
});
