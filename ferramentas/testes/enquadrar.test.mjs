import { test } from "node:test";
import assert from "node:assert/strict";
import { enquadrar, projetar, TAMANHOS, CABECA } from "../enquadrar.mjs";

const um = [{ x: 0, z: -2, altura: 1.6 }];
const alturaCabecaNaTela = (cam, a) => {
  const yc = a.altura * (1 - CABECA / 2), d = a.altura * CABECA;
  const topo = projetar(cam, [a.x, yc + d / 2, a.z]), baixo = projetar(cam, [a.x, yc - d / 2, a.z]);
  return baixo[1] - topo[1];
};

for (const [nome, frac] of Object.entries(TAMANHOS)) {
  test(`tamanho ${nome}: cabeça ocupa cerca de ${frac * 100}% da altura do quadro`, () => {
    const cam = enquadrar(um, { tamanho: nome });
    const h = alturaCabecaNaTela(cam, um[0]);
    assert.ok(Math.abs(h - frac) < 0.04, `${nome}: ${h.toFixed(3)} esperado ${frac}`);
  });
}

test("rosto fica acima da faixa da legenda (0,62)", () => {
  for (const t of ["close", "medio", "inteiro"]) {
    const cam = enquadrar(um, { tamanho: t });
    const p = projetar(cam, [0, 1.6 * 0.85, -2]);
    assert.ok(p[1] < 0.62, `${t}: rosto em ${p[1].toFixed(2)}`);
  }
});

test("grupo de 3 recua até todas as cabeças caberem", () => {
  const g = [-0.7, 0, 0.7].map((x) => ({ x, z: -2, altura: 1.6 }));
  const cam = enquadrar(g, { tamanho: "close" });
  for (const a of g) { const p = projetar(cam, [a.x, a.altura * 0.85, a.z]); assert.ok(p && p[0] > 0.05 && p[0] < 0.95); }
});

test("ângulos baixo, alto e topo olham para o grupo", () => {
  for (const angulo of ["baixo", "alto", "topo"]) {
    const cam = enquadrar(um, { tamanho: "medio", angulo });
    const p = projetar(cam, [0, 1.3, -2]);
    assert.ok(p && p[0] > 0.3 && p[0] < 0.7, angulo);
  }
  assert.ok(enquadrar(um, { angulo: "alto" }).pos[1] > enquadrar(um, { angulo: "olho" }).pos[1]);
});

test("tamanho desconhecido dá erro claro", () => assert.throws(() => enquadrar(um, { tamanho: "gigante" }), /desconhecido/));
