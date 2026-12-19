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
