#!/usr/bin/env node
// Validador da planta de cena do canal "E se ontem fosse hoje?".
// Uso: node validar-planta.mjs planta.json [pasta-de-saida]
// Sai com código 1 se houver qualquer ERRO. AVISOS não bloqueiam, mas devem ser lidos.
// Sem dependências: roda com Node 18+.
//
// O que confere (tudo em metros, Y para cima, chão em y = 0):
//  1. Escala: altura de personagens e objetos dentro da faixa real do tipo.
//  2. Objetos: nenhum atravessa outro, nenhum sai da sala ou entra em parede,
//     e quem está "sobre" outro tem o centro em cima do apoio.
//  3. Personagens: posição inicial, final e todo o caminho livres de objetos e paredes;
//     dois personagens nunca ocupam o mesmo lugar no mesmo instante.
//  4. Câmera: em todos os instantes amostrados fica dentro da sala, longe das paredes
//     e fora de qualquer objeto.
//  5. Enquadramento 9:16: cada personagem visível cabe no quadro conforme o
//     enquadramento pedido, e a cabeça não fica na faixa da legenda.
//  6. Linha de visão (aviso): objeto tapando a cabeça do personagem principal.
// Também desenha uma planta vista de cima (SVG) por cenário, para revisão visual.

import fs from "node:fs";
import path from "node:path";

const [, , arquivo, saidaArg] = process.argv;
if (!arquivo) {
  console.error("Uso: node validar-planta.mjs planta.json [pasta-de-saida]");
  process.exit(2);
}
const planta = JSON.parse(fs.readFileSync(arquivo, "utf8"));
// Cabeça de verdade (mesmas medidas do render): a cabeça é bem mais larga que o tronco e o cabelo sobe acima dela.
import { medidasDe } from "../src/biblioteca/personagens/poses.ts";
import { posAtor as posAtorTempo } from "../src/nucleo/tempo.ts";
const arqEp = path.join(path.dirname(arquivo), "episodio.json");
const visuais = fs.existsSync(arqEp) ? JSON.parse(fs.readFileSync(arqEp, "utf8")).visual ?? {} : {};
function cabecaDe(id, ficha) {
  const forma = visuais[id]?.forma ?? {};
  const m = medidasDe(ficha, forma);
  const cabelo = ["coque", "topete", "cacho"].includes(forma.cabelo) ? 0.35 : 0.05;
  return { raio: m.cabecaR * 1.15, topo: m.troncoA + m.pernaL + m.cabecaR * (0.86 + 0.98 + cabelo) };
}
const saida = saidaArg || path.dirname(path.resolve(arquivo));

const TOL = 0.01; // 1 cm de tolerância de contato
const erros = [];
const avisos = [];
const erro = (onde, msg) => erros.push(`[${onde}] ${msg}`);
const aviso = (onde, msg) => avisos.push(`[${onde}] ${msg}`);

// ---------- Tabela de proporções reais (altura total em metros) ----------
const ALTURAS = {
  adulto: [1.5, 1.95], idoso: [1.45, 1.85], crianca: [0.9, 1.45], bebe: [0.5, 0.9],
  cachorro: [0.3, 0.85], cavalo: [1.4, 1.8], burro: [1.0, 1.45], galinha: [0.3, 0.5],
  porta: [2.0, 2.2], portao: [1.5, 2.6], janela: [0.8, 1.6], mesa: [0.7, 0.8],
  bancada: [0.85, 1.0], balcao: [0.9, 1.1], pia: [0.85, 0.95], fogao: [0.85, 0.95],
  fogao_lenha: [0.75, 0.95], cadeira: [0.8, 1.0], banco: [0.42, 0.75], sofa: [0.75, 0.95],
  cama: [0.4, 0.65], armario: [1.7, 2.2], estante: [1.6, 2.2], geladeira: [1.5, 1.9],
  filtro_barro: [0.35, 0.6], pote: [0.2, 0.7], moringa: [0.25, 0.45], caixa: [0.2, 0.8],
  barril: [0.8, 1.0], carroca: [1.0, 1.6], carro: [1.4, 1.65], bicicleta: [0.95, 1.15],
  poste: [4.0, 9.0], casa_terrea: [3.0, 4.5], muro: [1.0, 2.5], computador: [0.3, 0.55],
  panela: [0.15, 0.45], janela: [0.8, 1.6], relogio: [0.2, 0.5], tapete: [0.005, 0.04], planta: [0.3, 1.3], bolo: [0.08, 0.3], papel: [0.002, 0.03], lata: [0.3, 0.7], freezer: [0.8, 0.95],
  ar_condicionado: [0.25, 0.35], ventilador_pe: [1.0, 1.5], lampiao: [0.25, 0.45],
};
// Assento: altura do topo do assento (onde a pessoa senta)
const ASSENTO = { cadeira: [0.42, 0.48], banco: [0.42, 0.75], sofa: [0.4, 0.48] };

// ---------- Geometria ----------
const v = {
  sub: (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]],
  add: (a, b) => [a[0] + b[0], a[1] + b[1], a[2] + b[2]],
  mul: (a, s) => [a[0] * s, a[1] * s, a[2] * s],
  dot: (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2],
  cross: (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]],
  len: (a) => Math.hypot(a[0], a[1], a[2]),
  norm: (a) => { const l = Math.hypot(a[0], a[1], a[2]) || 1; return [a[0] / l, a[1] / l, a[2] / l]; },
  lerp: (a, b, t) => a.map((x, i) => x + (b[i] - x) * t),
};
const smootherstep = (t) => t * t * t * (t * (6 * t - 15) + 10);

// Caixa orientada: centro [x,z], tamanho [largura(x), profundidade(z), altura], rotacao em graus no eixo Y
function caixa(o, base) {
  const r = ((o.rotacao || 0) * Math.PI) / 180;
  return {
    id: o.id, cx: o.centro[0], cz: o.centro[1], hx: o.tamanho[0] / 2, hz: o.tamanho[1] / 2,
    y0: base, y1: base + o.tamanho[2], c: Math.cos(r), s: Math.sin(r),
  };
}
const paraLocal = (b, x, z) => {
  const dx = x - b.cx, dz = z - b.cz;
  return [dx * b.c + dz * b.s, -dx * b.s + dz * b.c];
};
const cantos = (b) => [[-1, -1], [1, -1], [1, 1], [-1, 1]].map(([i, k]) => {
  const lx = i * b.hx, lz = k * b.hz;
  return [b.cx + lx * b.c - lz * b.s, b.cz + lx * b.s + lz * b.c];
});
// Penetração entre duas caixas no plano XZ (SAT). > 0 significa que se sobrepõem.
function penetracaoXZ(a, b) {
  const eixos = [[a.c, a.s], [-a.s, a.c], [b.c, b.s], [-b.s, b.c]];
  let menor = Infinity;
  const ca = cantos(a), cb = cantos(b);
  for (const [ex, ez] of eixos) {
    const pa = ca.map(([x, z]) => x * ex + z * ez), pb = cb.map(([x, z]) => x * ex + z * ez);
    const p = Math.min(Math.max(...pa), Math.max(...pb)) - Math.max(Math.min(...pa), Math.min(...pb));
    if (p <= 0) return 0;
    menor = Math.min(menor, p);
  }
  return menor;
}
const sobreposicaoY = (a, b) => Math.min(a.y1, b.y1) - Math.max(a.y0, b.y0);
// Distância de um ponto (x,z) até a caixa no plano XZ (0 se dentro)
function distXZ(b, x, z) {
  const [lx, lz] = paraLocal(b, x, z);
  const qx = Math.max(Math.abs(lx) - b.hx, 0), qz = Math.max(Math.abs(lz) - b.hz, 0);
  return Math.hypot(qx, qz);
}
const pontoDentro3D = (b, p, margem = 0) => {
  const [lx, lz] = paraLocal(b, p[0], p[2]);
  return Math.abs(lx) < b.hx + margem && Math.abs(lz) < b.hz + margem && p[1] > b.y0 - margem && p[1] < b.y1 + margem;
};
// Raio contra caixa (slab test no espaço local). Retorna true se o segmento a->b atravessa a caixa.
function segmentoCruza(bx, a, b) {
  const [ax, az] = paraLocal(bx, a[0], a[2]);
  const [bx2, bz] = paraLocal(bx, b[0], b[2]);
  const o = [ax, a[1], az], d = [bx2 - ax, b[1] - a[1], bz - az];
  const min = [-bx.hx, bx.y0, -bx.hz], max = [bx.hx, bx.y1, bx.hz];
  let t0 = 0, t1 = 1;
  for (let i = 0; i < 3; i++) {
    if (Math.abs(d[i]) < 1e-9) { if (o[i] < min[i] || o[i] > max[i]) return false; continue; }
    let ta = (min[i] - o[i]) / d[i], tb = (max[i] - o[i]) / d[i];
    if (ta > tb) [ta, tb] = [tb, ta];
    t0 = Math.max(t0, ta); t1 = Math.min(t1, tb);
    if (t0 > t1) return false;
  }
  return t1 > 0.02 && t0 < 0.98;
}

// ---------- Leitura dos cenários ----------
const quadro = Object.assign({ aspecto: 9 / 16, margem: 0.03, faixaLegenda: [0.62, 0.78] }, planta.quadro || {});
const personagens = planta.personagens || {};
const cenarios = {};

for (const [id, p] of Object.entries(personagens)) {
  const faixa = p.alturaReal || ALTURAS[p.tipo];
  if (!faixa) erro(`personagem ${id}`, `tipo "${p.tipo}" desconhecido. Use: ${Object.keys(ALTURAS).slice(0, 8).join(", ")}...`);
  else if (p.altura < faixa[0] * 0.9 || p.altura > faixa[1] * 1.1)
    erro(`personagem ${id}`, `altura ${p.altura} m fora da faixa real de ${p.tipo} (${faixa[0]} a ${faixa[1]} m, com 10% de folga cartoon).`);
  if (!(p.raio > 0)) erro(`personagem ${id}`, `falta "raio" (meia largura dos ombros, em geral 0.22 a 0.35 m).`);
}

for (const [cid, c] of Object.entries(planta.cenarios || {})) {
  const onde = `cenário ${cid}`;
  const L = c.limites; // {x:[min,max], z:[min,max]}
  if (!L) { erro(onde, `falta "limites" {x:[min,max], z:[min,max]}.`); continue; }
  const interno = !c.externo;
  const alturaSala = c.alturaTeto || (interno ? 2.8 : 50);
  if (interno && (alturaSala < 2.4 || alturaSala > 4.5)) aviso(onde, `pé-direito de ${alturaSala} m é incomum (2.4 a 4.5 m).`);
  const caixas = {};
  const objs = c.objetos || [];
  // Paredes internas viram caixas da altura do teto
  (c.paredes || []).forEach((p, i) => {
    const dx = p.ate[0] - p.de[0], dz = p.ate[1] - p.de[1];
    const comp = Math.hypot(dx, dz);
    const id = p.id || `parede${i + 1}`;
    caixas[id] = caixa({ id, centro: [(p.de[0] + p.ate[0]) / 2, (p.de[1] + p.ate[1]) / 2], tamanho: [comp, p.espessura || 0.15, p.altura || alturaSala], rotacao: (-Math.atan2(dz, dx) * 180) / Math.PI }, 0);
    caixas[id].parede = true;
  });
  // Objetos em ordem de apoio (quem está "sobre" outro depois do apoio)
  const pendentes = [...objs];
  let guarda = 0;
  while (pendentes.length && guarda++ < 1000) {
    const o = pendentes.shift();
    const apoio = o.sobre && o.sobre !== "chao" ? o.sobre : null;
    if (apoio && !caixas[apoio]) {
      if (!objs.find((x) => x.id === apoio)) { erro(onde, `"${o.id}" está sobre "${apoio}", que não existe.`); continue; }
      pendentes.push(o); continue;
    }
    if (!o.id || !o.centro || !o.tamanho) { erro(onde, `objeto sem id, centro [x,z] ou tamanho [larg, prof, alt]: ${JSON.stringify(o)}`); continue; }
    if (caixas[o.id]) { erro(onde, `id repetido: "${o.id}".`); continue; }
    const base = o.base !== undefined ? o.base : apoio ? caixas[apoio].y1 : 0;
    const b = caixa(o, base);
    b.apoio = apoio; b.tipo = o.tipo; b.assento = o.assento;
    caixas[o.id] = b;
    // Escala
    const faixa = o.alturaReal || ALTURAS[o.tipo];
    if (!o.tipo) aviso(onde, `"${o.id}" sem "tipo": a escala não pôde ser conferida.`);
    else if (!faixa) erro(onde, `"${o.id}": tipo "${o.tipo}" fora da tabela. Declare "alturaReal": [min, max] em metros, do objeto real.`);
    else if (o.tamanho[2] < faixa[0] * 0.85 || o.tamanho[2] > faixa[1] * 1.15) {
      if (o.exagero) aviso(onde, `"${o.id}" (${o.tipo}) com ${o.tamanho[2]} m, exagero declarado: "${o.exagero}".`);
      else erro(onde, `"${o.id}" (${o.tipo}) com ${o.tamanho[2]} m de altura, fora da faixa real ${faixa[0]} a ${faixa[1]} m. Corrija ou declare "exagero" com o motivo.`);
    }
    if (ASSENTO[o.tipo] && o.assento === undefined) aviso(onde, `"${o.id}" é ${o.tipo}: informe "assento" (altura do topo do assento).`);
    if (ASSENTO[o.tipo] && o.assento !== undefined && (o.assento < ASSENTO[o.tipo][0] - 0.03 || o.assento > ASSENTO[o.tipo][1] + 0.03))
      erro(onde, `"${o.id}": assento a ${o.assento} m, fora do real (${ASSENTO[o.tipo][0]} a ${ASSENTO[o.tipo][1]} m).`);
    // Apoio
    if (apoio) {
      const s = caixas[apoio];
      if (distXZ(s, b.cx, b.cz) > 0) erro(onde, `"${o.id}" está sobre "${apoio}", mas o centro dele fica fora do tampo (flutuando).`);
    }
    // Dentro da sala
    for (const [x, z] of cantos(b)) {
      if (x < L.x[0] - TOL || x > L.x[1] + TOL || z < L.z[0] - TOL || z > L.z[1] + TOL) {
        erro(onde, `"${o.id}" sai dos limites ${interno ? "da sala (entra na parede)" : "do cenário"}: canto em (${x.toFixed(2)}, ${z.toFixed(2)}).`);
        break;
      }
    }
    if (interno && b.y1 > alturaSala + TOL) erro(onde, `"${o.id}" atravessa o teto (${b.y1.toFixed(2)} m > ${alturaSala} m).`);
  }
  // Sobreposição entre objetos
  const lista = Object.values(caixas);
  for (let i = 0; i < lista.length; i++)
    for (let j = i + 1; j < lista.length; j++) {
      const a = lista[i], b = lista[j];
      if (a.apoio === b.id || b.apoio === a.id) continue;
      if (a.tipo === "tapete" || b.tipo === "tapete") continue; // piso: gente e móveis ficam por cima
      if (a.parede && b.parede) continue;
      const pxz = penetracaoXZ(a, b), py = sobreposicaoY(a, b);
      if (pxz > TOL && py > TOL)
        erro(onde, `"${a.id}" e "${b.id}" ocupam o mesmo espaço (${(pxz * 100).toFixed(0)} cm de invasão). Afaste ou encolha um deles.`);
    }
  cenarios[cid] = { ...c, L, interno, alturaSala, caixas };
}

// ---------- Cenas ----------
function cameraEm(cam, t) {
  // cam.pontos: [{t (0 a 1), pos:[x,y,z], alvo:[x,y,z], fov, roll}] interpolados com smootherstep entre pontos
  const ps = cam.pontos;
  if (t <= ps[0].t) return ps[0];
  for (let i = 0; i < ps.length - 1; i++) {
    const a = ps[i], b = ps[i + 1];
    if (t <= b.t) {
      const u = smootherstep((t - a.t) / (b.t - a.t || 1));
      return { pos: v.lerp(a.pos, b.pos, u), alvo: v.lerp(a.alvo, b.alvo, u), fov: a.fov + (b.fov - a.fov) * u, roll: (a.roll || 0) + ((b.roll || 0) - (a.roll || 0)) * u };
    }
  }
  return ps[ps.length - 1];
}
function projetar(cam, p) {
  const f = v.norm(v.sub(cam.alvo, cam.pos));
  let r = v.norm(v.cross(f, [0, 1, 0]));
  let u = v.cross(r, f);
  const ro = ((cam.roll || 0) * Math.PI) / 180;
  if (ro) { const r2 = v.add(v.mul(r, Math.cos(ro)), v.mul(u, Math.sin(ro))); u = v.add(v.mul(u, Math.cos(ro)), v.mul(r, -Math.sin(ro))); r = r2; }
  const d = v.sub(p, cam.pos), z = v.dot(d, f);
  if (z <= 0.05) return null; // atrás da câmera
  const th = Math.tan(((cam.fov * Math.PI) / 180) / 2);
  const nx = v.dot(d, r) / (z * th * quadro.aspecto), ny = v.dot(d, u) / (z * th);
  return [(nx + 1) / 2, (1 - ny) / 2]; // fração da largura e da altura, a partir do canto superior esquerdo
}
const ATOR_AMOSTRAS = 21;
import { EXPRESSOES as EXPR_LISTA } from "../src/biblioteca/personagens/rosto.ts";
const EXPRESSOES = [...EXPR_LISTA];
const HUMORES = ["leve", "comico", "tenso", "conflito", "susto", "alivio", "emocionante", "revelacao", "misterio", "reflexivo"];
const HUMANOS = new Set(["adulto", "idoso", "crianca", "bebe"]);
const usoExpr = {}, cenasDe = {};

for (const cena of planta.cenas || []) {
  const onde = `cena ${cena.n}`;
  const c = cenarios[cena.cenario];
  if (!c) { erro(onde, `cenário "${cena.cenario}" não existe na planta.`); continue; }
  const caixas = Object.values(c.caixas);
  // Atores
  const atores = (cena.atores || []).map((a) => {
    const p = personagens[a.id];
    if (!p) { erro(onde, `personagem "${a.id}" sem ficha em "personagens".`); return null; }
    const de = a.de, ate = a.ate || a.de;
    let base = 0, altura = p.altura;
    if (a.pose === "sentado") {
      const s = c.caixas[a.assento];
      if (!s) erro(onde, `"${a.id}" sentado sem "assento" válido (id de cadeira, banco ou sofá).`);
      else {
        if (!ASSENTO[s.tipo]) erro(onde, `"${a.id}" sentado em "${s.id}", que não é assento (${s.tipo}).`);
        if (distXZ(s, de[0], de[1]) > 0.05) erro(onde, `"${a.id}" sentado fora da cadeira "${s.id}" (está flutuando ao lado dela).`);
        if (a.ate && v.len([ate[0] - de[0], 0, ate[1] - de[1]]) > 0.01) erro(onde, `"${a.id}" anda sentado: quem senta não se desloca na mesma cena.`);
      }
      altura = p.altura * 0.72; // topo da cabeça sentado
    }
    const cab = cabecaDe(a.id, p);
    const escalaSent = a.pose === "sentado" ? 0.72 : 1;
    return { ...a, ficha: p, de, ate, base, altura: Math.max(altura, cab.topo * escalaSent), raio: p.raio, raioCabeca: cab.raio };
  }).filter(Boolean);
  const posAtor = (a, t) => posAtorTempo(a, t); // mesma interpolação do render (src/nucleo/tempo.ts), com rota e janela

  for (const a of atores) {
    const L = c.L;
    const ja = new Set();
    for (let k = 0; k < ATOR_AMOSTRAS; k++) {
      const t = k / (ATOR_AMOSTRAS - 1);
      const [x, z] = posAtor(a, t);
      const quando = k === 0 ? "no início" : k === ATOR_AMOSTRAS - 1 ? "no fim" : `em ${Math.round(t * 100)}% do caminho`;
      if (!ja.has("lim") && (x - a.raio < L.x[0] - TOL || x + a.raio > L.x[1] + TOL || z - a.raio < L.z[0] - TOL || z + a.raio > L.z[1] + TOL)) {
        ja.add("lim"); erro(onde, `"${a.id}" ${quando} sai ${c.interno ? "da sala (entra na parede)" : "do cenário"} em (${x.toFixed(2)}, ${z.toFixed(2)}).`);
      }
      for (const b of caixas) {
        if (ja.has(b.id) || b.id === a.assento || b.tipo === "tapete") continue;
        const corpo = { y0: a.base, y1: a.base + a.altura };
        if (sobreposicaoY(corpo, b) <= TOL) continue;
        const d = distXZ(b, x, z);
        if (d < a.raio - TOL) {
          ja.add(b.id);
          erro(onde, `"${a.id}" atravessa "${b.id}" ${quando} (${((a.raio - d) * 100).toFixed(0)} cm dentro). Mude o caminho ou a posição.`);
        }
      }
    }
  }
  for (let i = 0; i < atores.length; i++)
    for (let j = i + 1; j < atores.length; j++)
      for (let k = 0; k < ATOR_AMOSTRAS; k++) {
        const t = k / (ATOR_AMOSTRAS - 1);
        const [ax, az] = posAtor(atores[i], t), [bx, bz] = posAtor(atores[j], t);
        if (Math.hypot(ax - bx, az - bz) < atores[i].raio + atores[j].raio - TOL) {
          erro(onde, `"${atores[i].id}" e "${atores[j].id}" se atravessam em ${Math.round(t * 100)}% da cena.`); break;
        }
      }

  // Câmera
  const cam = cena.camera;
  if (!cam || !Array.isArray(cam.pontos) || cam.pontos.length < 2) { erro(onde, `câmera precisa de "pontos" com pelo menos 2 keyframes (t 0 e t 1).`); continue; }
  if (cam.pontos[0].t !== 0 || cam.pontos[cam.pontos.length - 1].t !== 1) erro(onde, `o primeiro ponto da câmera deve ter t 0 e o último t 1.`);
  const margemParede = c.interno ? 0.3 : 0;
  const amostrasCam = 41;
  const jaCam = new Set();
  const enq = cena.enquadramento || "inteiro";
  const visiveis = new Set(cena.visiveis || atores.map((a) => a.id));
  const principal = cena.principal || atores[0]?.id;
  const escala = cena.escala;
  const ESCALAS = ["aberto", "medio", "close", "detalhe"];
  if (!ESCALAS.includes(escala)) erro(onde, `"escala" deve ser um de: ${ESCALAS.join(", ")}.`);
  if (escala === "detalhe" && !cena.foco) erro(onde, `plano de detalhe precisa de "foco" (id do objeto ou "maos:<personagem>").`);
  for (const a of atores) if (visiveis.has(a.id) && !a.acao) aviso(onde, `"${a.id}" está em cena sem "acao": personagem parado. Diga o que ele faz.`);
  const dur = cena.duracao || 3;
  // Velocidade de câmera (pedido: nada acelerado)
  const VMAX = cena.velocidadeMax || 1.2, GMAX = 30;
  for (let k = 0; k < 40; k++) {
    const t0 = k / 40, t1 = (k + 1) / 40, dt = dur / 40;
    const a = cameraEm(cam, t0), b = cameraEm(cam, t1);
    const vel = v.len(v.sub(b.pos, a.pos)) / dt;
    const fa = v.norm(v.sub(a.alvo, a.pos)), fb = v.norm(v.sub(b.alvo, b.pos));
    const giro = (Math.acos(Math.min(1, v.dot(fa, fb))) * 180) / Math.PI / dt;
    if (vel > VMAX) { erro(onde, `câmera rápida demais: ${vel.toFixed(2)} m/s (máx ${VMAX}). Alongue a cena ou encurte o trajeto.`); break; }
    if (giro > GMAX) { erro(onde, `câmera gira rápido demais: ${giro.toFixed(0)}°/s (máx ${GMAX}).`); break; }
    if (v.len(v.sub(a.alvo, a.pos)) < 0.6) { erro(onde, `alvo da câmera a menos de 60 cm da lente em ${Math.round(t0 * 100)}%: gera quadro vazio.`); break; }
  }
  // Câmera suave (tutorial de referência, 23/12): todo movimento acelera, chega ao pico UMA vez e desacelera.
  // Parar no meio e andar de novo (tranco) ou tremer reprova: o movimento tem que vir da atuação, não da câmera.
  {
    const vs = [];
    for (let k = 0; k < 60; k++) {
      const a = cameraEm(cam, k / 60), b = cameraEm(cam, (k + 1) / 60);
      const fa = v.norm(v.sub(a.alvo, a.pos)), fb = v.norm(v.sub(b.alvo, b.pos));
      vs.push(v.len(v.sub(b.pos, a.pos)) + Math.acos(Math.min(1, v.dot(fa, fb))) * 2 + Math.abs((b.fov - a.fov) * 0.02) + Math.abs(((b.roll || 0) - (a.roll || 0)) * 0.02));
    }
    const max = Math.max(...vs);
    if (max > 1e-4) {
      let picos = 0, subindo = false, vale = Infinity, ultimoPico = 0;
      for (let k = 1; k < vs.length; k++) {
        if (vs[k] > vs[k - 1] + max * 1e-3) { if (!subindo && ultimoPico && vale < ultimoPico * 0.5) picos++; subindo = true; }
        else if (vs[k] < vs[k - 1] - max * 1e-3) { if (subindo) { ultimoPico = Math.max(ultimoPico, vs[k - 1]); if (!picos) picos = 1; vale = vs[k]; } subindo = false; vale = Math.min(vale, vs[k]); }
      }
      if (picos > 1) erro(onde, `câmera dá tranco: o movimento para e recomeça ${picos - 1} vez(es). Use um movimento só (2 pontos) que acelera e desacelera.`);
    }
  }
  // HUD, recibos, mapas, setas: retângulos em fração da tela [x0, y0, x1, y1]
  for (const h of cena.hud || []) {
    const [x0, y0, x1, y1] = h.caixa, m = quadro.margem, [f0, f1] = quadro.faixaLegenda;
    if (x0 < m || y0 < m || x1 > 1 - m || y1 > 1 - m) erro(onde, `HUD "${h.id}" sai da tela.`);
    if ((x1 - x0) * (y1 - y0) > 0.22) erro(onde, `HUD "${h.id}" ocupa ${Math.round((x1 - x0) * (y1 - y0) * 100)}% da tela (máx 22%). Diminua.`);
    if (y1 > f0 && y0 < f1) erro(onde, `HUD "${h.id}" invade a faixa da legenda.`);
    h._r = [x0, y0, x1, y1];
  }
  const tamanhoPrincipal = [];
  // de costas: quem é o principal e anda para longe da câmera aparece de costas (o render vira o corpo para onde anda)
  {
    const pr = atores.find((a) => a.id === principal);
    if (pr) {
      let costas = 0, n = 0;
      for (let k = 0; k < 20; k++) {
        const t = k / 20, [x0, z0] = posAtor(pr, t), [x1, z1] = posAtor(pr, t + 0.05);
        const vx = x1 - x0, vz = z1 - z0, vl = Math.hypot(vx, vz);
        n++;
        if (vl / (0.05 * cena.duracao) < 0.1) continue;
        const q = cameraEm(cam, t), cx = x0 - q.pos[0], cz = z0 - q.pos[2], cl = Math.hypot(cx, cz);
        if ((vx * cx + vz * cz) / (vl * cl) > 0.55) costas++;
      }
      if (costas / n > 0.3) erro(onde, `"${pr.id}" (principal) anda de costas para a câmera em ${Math.round((costas / n) * 100)}% da cena. Ponha a câmera na frente de quem anda.`);
    }
  }
  for (let k = 0; k < amostrasCam; k++) {
    const t = k / (amostrasCam - 1);
    const q = cameraEm(cam, t);
    const quando = `em ${Math.round(t * 100)}% da cena`;
    if (q.fov < 14 || q.fov > 75) { if (!jaCam.has("fov")) { jaCam.add("fov"); erro(onde, `fov ${q.fov.toFixed(0)}° fora do aceitável (14 a 75°) ${quando}.`); } }
    const [x, y, z] = q.pos;
    if (c.interno && !jaCam.has("sala") && (x < c.L.x[0] + margemParede || x > c.L.x[1] - margemParede || z < c.L.z[0] + margemParede || z > c.L.z[1] - margemParede || y < 0.15 || y > c.alturaSala - 0.2)) {
      jaCam.add("sala"); erro(onde, `câmera ${quando} fica a menos de ${margemParede} m da parede, no chão ou no teto (${x.toFixed(2)}, ${y.toFixed(2)}, ${z.toFixed(2)}). Diminua o movimento ou use lente mais aberta em vez de recuar.`);
    }
    if (!c.interno && y < 0.15 && !jaCam.has("chao")) { jaCam.add("chao"); erro(onde, `câmera abaixo do chão ${quando}.`); }
    for (const b of caixas) if (!jaCam.has(b.id) && pontoDentro3D(b, q.pos, 0.15)) { jaCam.add(b.id); erro(onde, `câmera entra em "${b.id}" ${quando}.`); }
    // Enquadramento (início, meio e fim de cada trecho, a cada 10%)
    if (k % 4 !== 0) continue;
    for (const a of atores) {
      if (!visiveis.has(a.id)) continue;
      const [ax, az] = posAtor(a, t);
      const deAte = enq === "inteiro" || a.id !== principal ? [0, 1] : enq === "busto" ? [0.72, 1] : [0.84, 1];
      if (enq !== "inteiro" && a.id !== principal) continue; // em close, só o principal precisa caber
      const pts = [];
      for (const h of deAte) for (let ang = 0; ang < 8; ang++) {
        const r = h > 0.7 ? Math.max(a.raio * 0.55, a.raioCabeca ?? 0) : a.raio;
        pts.push([ax + Math.cos((ang * Math.PI) / 4) * r, a.base + a.altura * h, az + Math.sin((ang * Math.PI) / 4) * r]);
      }
      const proj = pts.map((p) => projetar(q, p));
      const chave = `enq-${a.id}`;
      if (proj.some((p) => !p)) { if (!jaCam.has(chave)) { jaCam.add(chave); erro(onde, `"${a.id}" fica atrás da câmera ${quando}.`); } continue; }
      const m = quadro.margem;
      const fora = proj.some(([sx, sy]) => sx < m || sx > 1 - m || sy < m || sy > 1 - m);
      if (fora && !jaCam.has(chave)) { jaCam.add(chave); erro(onde, `"${a.id}" cortado na borda do 9:16 ${quando} (enquadramento "${enq}"). Afaste a câmera, abra a lente ou centralize.`); }
      const cab = projetar(q, [ax, a.base + a.altura * 0.92, az]);
      for (const h of cena.hud || []) if (cab && h._r && cab[0] > h._r[0] && cab[0] < h._r[2] && cab[1] > h._r[1] && cab[1] < h._r[3] && !jaCam.has("hud" + a.id)) { jaCam.add("hud" + a.id); erro(onde, `HUD "${h.id}" tapa o rosto de "${a.id}" ${quando}.`); }
      if (a.id === principal) { const pe = projetar(q, [ax, a.base, az]), topo = projetar(q, [ax, a.base + a.altura, az]); if (pe && topo) tamanhoPrincipal.push(pe[1] - topo[1]); }
      const [f0, f1] = quadro.faixaLegenda;
      if (cab && cab[1] > f0 && cab[1] < f1 && !jaCam.has(chave + "leg")) { jaCam.add(chave + "leg"); erro(onde, `rosto de "${a.id}" cai na faixa da legenda ${quando}.`); }
      if (a.id === principal && enq === "busto" && !jaCam.has("escala")) {
        const topo = projetar(q, [ax, a.base + a.altura, az]), ombro = projetar(q, [ax, a.base + a.altura * 0.72, az]);
        const alt = topo && ombro ? ombro[1] - topo[1] : 0;
        // no 9:16 quem manda é a largura: a cabeça (bem mais larga que o tronco) não pode passar de 75% da largura
        const rc = a.raioCabeca ?? a.raio * 0.55, yc = a.base + a.altura * 0.85;
        const e1 = projetar(q, [ax - rc, yc, az]), e2 = projetar(q, [ax + rc, yc, az]);
        const larg = e1 && e2 ? Math.abs(e2[0] - e1[0]) : 0;
        if (larg > 0.75) { jaCam.add("escala"); erro(onde, `close de "${a.id}": a cabeça ocupa ${(larg * 100).toFixed(0)}% da largura ${quando} (máx 75%). Afaste a câmera.`); }
        else if (alt < 0.2 || alt > 0.7) { jaCam.add("escala"); aviso(onde, `close de "${a.id}": cabeça e ombros ocupam ${(alt * 100).toFixed(0)}% da altura ${quando} (ideal 20 a 60% no 9:16).`); }
      }
      if (a.id === principal && !jaCam.has("visao")) {
        const olho = [ax, a.base + a.altura * 0.92, az];
        const tapa = caixas.find((b) => !(cena.primeiroPlano || []).includes(b.id) && segmentoCruza(b, q.pos, olho));
        if (tapa) { jaCam.add("visao"); aviso(onde, `"${tapa.id}" tapa o rosto de "${a.id}" ${quando}. Se for primeiro plano proposital, liste em "primeiroPlano".`); }
      }
    }
  }
  // Personagens também ocupam espaço para a câmera: ela não entra no corpo de ninguém
  // e nenhum corpo pode tapar o foco do detalhe ou um objeto que precisa aparecer.
  const corpoEm = (a, t) => { const [x, z] = posAtor(a, t); return { id: a.id, cx: x, cz: z, hx: a.raio, hz: a.raio, y0: a.base, y1: a.base + a.altura, c: 1, s: 0 }; };
  const alvosVis = [...(cena.objetosVisiveis || []), ...(cena.foco && !String(cena.foco).startsWith("maos:") ? [cena.foco] : [])];
  const jaCorpo = new Set();
  for (let k = 0; k <= 10; k++) {
    const t = k / 10, q = cameraEm(cam, t);
    for (const a of atores) {
      const corpo = corpoEm(a, t);
      if (!jaCorpo.has("dentro" + a.id) && pontoDentro3D(corpo, q.pos, 0.12)) { jaCorpo.add("dentro" + a.id); erro(onde, `câmera entra no corpo de "${a.id}" em ${k * 10}% da cena.`); }
      for (const id of alvosVis) {
        const b = c.caixas[id]; if (!b) continue;
        const centro = [b.cx, (b.y0 + b.y1) / 2, b.cz];
        if (!jaCorpo.has(a.id + id) && segmentoCruza(corpo, q.pos, centro)) { jaCorpo.add(a.id + id); erro(onde, `"${a.id}" fica entre a câmera e "${id}" em ${k * 10}% da cena: o corpo tapa o que precisa aparecer. Ponha a câmera de lado ou por cima do ombro.`); }
      }
      if (String(cena.foco).startsWith("maos:") && String(cena.foco).slice(5) === a.id) {
        // mãos ficam à frente do peito, na direção do alvo da câmera; a câmera precisa ver o lado da frente
        const [x, z] = posAtor(a, t), dx = q.pos[0] - x, dz = q.pos[2] - z;
        if (Math.hypot(dx, dz) < a.raio + 0.15 && !jaCorpo.has("maos")) { jaCorpo.add("maos"); erro(onde, `câmera colada demais em "${a.id}" para ver as mãos.`); }
      }
    }
  }
  // Ninguém na frente de ninguém: a cabeça ou o corpo de quem está mais perto da câmera não pode tapar o rosto de quem está atrás.
  // Sobre o ombro proposital: liste o id de quem fica de costas em "sobreOmbro" (o rosto dele não precisa aparecer).
  {
    const sobre = new Set(cena.sobreOmbro || []);
    const vis = atores.filter((a) => visiveis.has(a.id));
    const tapados = {};
    const N = 11;
    for (let k = 0; k < N; k++) {
      const t = k / (N - 1), q = cameraEm(cam, t);
      for (const tras of vis) {
        if (sobre.has(tras.id)) continue;
        const [tx, tz] = posAtor(tras, t);
        const yc = tras.base + tras.altura - tras.raioCabeca * 1.05, rc = tras.raioCabeca * 0.75;
        const amostra = [[0, 0], ...[0, 1, 2, 3, 4, 5, 6, 7].map((i) => [Math.cos((i * Math.PI) / 4) * rc, Math.sin((i * Math.PI) / 4) * rc])].map(([dx, dy]) => projetar(q, [tx + dx, yc + dy, tz]));
        if (amostra.some((p) => !p)) continue;
        const dTras = v.len(v.sub([tx, yc, tz], q.pos));
        for (const frente of vis) {
          if (frente === tras) continue;
          const [fx, fz] = posAtor(frente, t);
          const fc = frente.base + frente.altura - frente.raioCabeca * 1.05;
          if (v.len(v.sub([fx, fc, fz], q.pos)) >= dTras - 0.05) continue; // só quem está mais perto da câmera tapa
          const cabF = projetar(q, [fx, fc, fz]), bordaF = projetar(q, [fx + frente.raioCabeca, fc, fz]);
          const ombroF = projetar(q, [fx, frente.base + frente.altura * 0.62, fz]), peF = projetar(q, [fx, frente.base, fz]), ladoF = projetar(q, [fx + frente.raio, frente.base + frente.altura * 0.4, fz]);
          if (!cabF || !bordaF || !ombroF || !peF || !ladoF) continue;
          const rr = Math.abs(bordaF[0] - cabF[0]) * quadro.aspecto, meia = Math.abs(ladoF[0] - ombroF[0]);
          const cobre = amostra.filter(([sx, sy]) => Math.hypot((sx - cabF[0]) * quadro.aspecto, sy - cabF[1]) < rr || (Math.abs(sx - ombroF[0]) < meia && sy > ombroF[1] && sy < peF[1])).length;
          if (cobre >= 4) { const ch = frente.id + ">" + tras.id; tapados[ch] = (tapados[ch] || 0) + 1; }
        }
      }
    }
    for (const [ch, n] of Object.entries(tapados)) {
      if (n / N < 0.2) continue;
      const [f, tr] = ch.split(">");
      erro(onde, `"${f}" fica na frente de "${tr}" e tapa o rosto dele em ${Math.round((n / N) * 100)}% da cena. Abra os dois em diagonal para a câmera, mude o ângulo ou, se for sobre o ombro proposital, ponha "${tr}" fora do rosto e liste "${f}" em "sobreOmbro".`);
    }
  }
  // Regras de rosto (regrasDeCena >= 2, obrigatório do ep. 12 em diante): toda cena diz o humor,
  // todo personagem visível diz a expressão, e "brava" só aparece em cena de conflito.
  if ((planta.regrasDeCena ?? 0) >= 2) {
    if (!HUMORES.includes(cena.humor)) erro(onde, `cena sem "humor" válido (${HUMORES.join(", ")}). Ver docs/regras-de-cena.md.`);
    for (const a of atores) {
      if (!visiveis.has(a.id) || !HUMANOS.has(a.ficha.tipo)) continue;
      const exprs = [a.expressao, ...(a.sequencia || []).map((p) => p.expressao)].filter(Boolean);
      if (!a.expressao) erro(onde, `"${a.id}" visível sem "expressao" (o rosto não pode ficar no automático).`);
      for (const e of exprs) {
        if (!EXPRESSOES.includes(e)) erro(onde, `"${a.id}": expressão "${e}" não existe (ver src/biblioteca/personagens/rosto.ts).`);
        if (e === "brava" && !["conflito", "tenso"].includes(cena.humor)) erro(onde, `"${a.id}" brava numa cena de humor "${cena.humor}": brava só em conflito ou tensão.`);
        (usoExpr[a.id] ||= new Set()).add(e);
      }
      if (!a.olhar && !a.olhaPara) aviso(onde, `"${a.id}" sem "olhar": diga para onde os olhos vão (camera, baixo, objeto ou id de outro personagem).`);
      (cenasDe[a.id] ||= 0), cenasDe[a.id]++;
    }
  }
  // Objetos que precisam aparecer inteiros (placas, telas, cestas, o foco do detalhe)
  const objVis = [...(cena.objetosVisiveis || []), ...(cena.foco && !String(cena.foco).startsWith("maos:") ? [cena.foco] : [])];
  for (const id of objVis) {
    const b = c.caixas[id];
    if (!b) { erro(onde, `objeto visível "${id}" não existe no cenário.`); continue; }
    for (const t of [0, 0.5, 1]) {
      const q = cameraEm(cam, t);
      const pts = cantos(b).flatMap(([x, z]) => [[x, b.y0, z], [x, b.y1, z]]).map((p) => projetar(q, p));
      if (pts.some((p) => !p || p[0] < quadro.margem || p[0] > 1 - quadro.margem || p[1] < quadro.margem || p[1] > 1 - quadro.margem)) {
        erro(onde, `"${id}" cortado na borda em ${Math.round(t * 100)}% da cena (placa, tela ou foco precisa aparecer inteiro).`); break;
      }
    }
  }
  // Escala do plano conferida pelo tamanho real do personagem na tela
  if (tamanhoPrincipal.length && (escala === "aberto" || escala === "medio")) {
    const maior = Math.max(...tamanhoPrincipal), menor = Math.min(...tamanhoPrincipal);
    if (escala === "aberto" && maior > 0.55) erro(onde, `plano "aberto" com "${principal}" ocupando ${Math.round(maior * 100)}% da altura: câmera colada. Aberto mostra o entorno (até 55%).`);
    if (escala === "aberto" && menor < 0.12) aviso(onde, `"${principal}" ocupa só ${Math.round(menor * 100)}% da altura: pequeno demais para ler a ação.`);
    if (escala === "medio" && (maior > 0.9 || menor < 0.35)) aviso(onde, `plano "medio" com "${principal}" ocupando ${Math.round(menor * 100)} a ${Math.round(maior * 100)}% da altura (ideal 40 a 85%).`);
  }
}

// Variedade de rosto: quem aparece em 6+ cenas precisa de 4+ expressões diferentes no episódio
for (const [id, n] of Object.entries(cenasDe)) if (n >= 6 && (usoExpr[id]?.size ?? 0) < 4) erro("rostos", `"${id}" aparece em ${n} cenas com só ${usoExpr[id]?.size ?? 0} expressões (${[...(usoExpr[id] ?? [])].join(", ")}). Mínimo 4: o rosto precisa contar a história.`);

// ---------- Regras de sequência entre cenas ----------
const cenas = planta.cenas || [];
const porFrase = {};
for (const cn of cenas) (porFrase[cn.frase] ||= []).push(cn);
for (const [f, lista] of Object.entries(porFrase)) {
  if (f === "undefined") { erro("sequência", `cenas sem "frase": toda cena precisa do número da frase do roteiro que ela ilustra.`); continue; }
  if (!["aberto", "medio"].includes(lista[0].escala)) aviso(`frase ${f}`, `começa em "${lista[0].escala}": abra em aberto ou médio para situar onde estamos.`);
  const temAcao = lista.some((cn) => cn.acaoNarrada);
  if (temAcao && !lista.some((cn) => cn.escala === "detalhe")) erro(`frase ${f}`, `ação narrada ("${lista.find((cn) => cn.acaoNarrada).acaoNarrada}") sem plano de detalhe mostrando o gesto.`);
}
for (let i = 1; i < cenas.length; i++) {
  const a = cenas[i - 1], b = cenas[i];
  if (a.cenario !== b.cenario || a.escala !== b.escala || !a.camera?.pontos || !b.camera?.pontos) continue;
  const da = v.norm(v.sub(a.camera.pontos.at(-1).alvo, a.camera.pontos.at(-1).pos)), db = v.norm(v.sub(b.camera.pontos[0].alvo, b.camera.pontos[0].pos));
  const ang = (Math.acos(Math.min(1, v.dot(da, db))) * 180) / Math.PI;
  if (ang < 30) aviso(`cenas ${a.n}→${b.n}`, `mesma escala e só ${ang.toFixed(0)}° de diferença: corte pula. Mude a escala ou gire 30° ou mais.`);
}

// ---------- Planta vista de cima (SVG) ----------
fs.mkdirSync(saida, { recursive: true });
for (const [cid, c] of Object.entries(cenarios)) {
  const esc = 80, pad = 40;
  const W = (c.L.x[1] - c.L.x[0]) * esc + pad * 2, H = (c.L.z[1] - c.L.z[0]) * esc + pad * 2;
  const X = (x) => (x - c.L.x[0]) * esc + pad, Z = (z) => (z - c.L.z[0]) * esc + pad;
  let s = `<svg xmlns="http://www.w3.org/2000/svg" width="${W}" height="${H}" font-family="sans-serif" font-size="11"><rect width="100%" height="100%" fill="#fff"/>`;
  s += `<rect x="${pad}" y="${pad}" width="${W - pad * 2}" height="${H - pad * 2}" fill="#f4efe6" stroke="#333" stroke-width="${c.interno ? 4 : 1}"/>`;
  for (const b of Object.values(c.caixas)) {
    const pts = cantos(b).map(([x, z]) => `${X(x)},${Z(z)}`).join(" ");
    s += `<polygon points="${pts}" fill="${b.parede ? "#555" : b.apoio ? "#c9a46b88" : "#9bb7d4aa"}" stroke="#223"/>`;
    if (!b.parede) s += `<text x="${X(b.cx)}" y="${Z(b.cz)}" text-anchor="middle">${b.id}</text>`;
  }
  for (const cena of (planta.cenas || []).filter((x) => x.cenario === cid)) {
    for (const a of cena.atores || []) {
      const ate = a.ate || a.de, r = (personagens[a.id]?.raio || 0.3) * esc;
      s += `<line x1="${X(a.de[0])}" y1="${Z(a.de[1])}" x2="${X(ate[0])}" y2="${Z(ate[1])}" stroke="#c33" stroke-dasharray="4 3"/>`;
      s += `<circle cx="${X(ate[0])}" cy="${Z(ate[1])}" r="${r}" fill="#c3333355"/><text x="${X(ate[0])}" y="${Z(ate[1]) - r - 2}" fill="#c33" text-anchor="middle">${a.id} c${cena.n}</text>`;
    }
    const ps = cena.camera?.pontos || [];
    if (ps.length) {
      s += `<polyline points="${ps.map((p) => `${X(p.pos[0])},${Z(p.pos[2])}`).join(" ")}" fill="none" stroke="#2a7" stroke-width="2"/>`;
      s += `<text x="${X(ps[0].pos[0]) + 4}" y="${Z(ps[0].pos[2]) - 4}" fill="#2a7">cam ${cena.n}</text>`;
    }
  }
  s += `</svg>`;
  fs.writeFileSync(path.join(saida, `planta-${cid}.svg`), s);
}

// ---------- Relatório ----------
console.log(`Cenários: ${Object.keys(cenarios).length} | Cenas: ${(planta.cenas || []).length}`);
if (erros.length) { console.log(`\nERROS (${erros.length}) — não renderize antes de corrigir:`); erros.forEach((e) => console.log("  ✗ " + e)); }
if (avisos.length) { console.log(`\nAVISOS (${avisos.length}):`); avisos.forEach((a) => console.log("  ! " + a)); }
if (!erros.length) console.log("\nAPROVADO: nenhuma sobreposição, atravessamento, câmera fora da sala ou corte no 9:16.");
console.log(`Plantas vistas de cima em: ${saida}`);
process.exit(erros.length ? 1 : 0);
