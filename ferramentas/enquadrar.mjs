#!/usr/bin/env node
// Enquadramento automático por tamanho de plano e ângulo (ideia do frameShot da skill 3d-cutout-shorts,
// reescrita para a planta em metros). Devolve UM ponto de câmera { pos, alvo, fov } com todas as cabeças
// dentro do quadro 9:16, acima da faixa da legenda, conferido por projeção real.
//
// Tamanho = altura da cabeça ÷ altura do quadro: close 0,36 · medio 0,22 · inteiro 0,14 · aberto 0,08.
// Ângulo: olho (padrão) · baixo (lente na altura do joelho) · alto (38° para baixo) · topo (60° para baixo).
// yaw (graus): 0 = câmera em +z olhando para −z; positivo gira a câmera para +x.
//
// Uso na linha de comando:
//   node ferramentas/enquadrar.mjs --alvos 1.2,-2.0:1.62 -0.4,-2.1:1.55 --tamanho medio --yaw 20 --angulo olho
// (cada alvo é x,z:altura do personagem; a base fica em 0, use ,base se precisar: x,z:altura:base)
// Uso em código: import { enquadrar } from "./enquadrar.mjs"
import { fileURLToPath } from "node:url";

export const TAMANHOS = { close: 0.36, medio: 0.22, inteiro: 0.14, aberto: 0.08 };
export const ANGULOS = { olho: null, baixo: "baixo", alto: 38, topo: 60 };
export const CABECA = 0.3; // cabeça cartoon = 30% da altura do personagem
const ASPECTO = 9 / 16;

const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]];
const dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
const norm = (a) => { const l = Math.hypot(...a) || 1; return a.map((x) => x / l); };

// Projeção igual à do validador: fração da largura e da altura a partir do canto superior esquerdo.
export function projetar(cam, p, aspecto = ASPECTO) {
  const f = norm(sub(cam.alvo, cam.pos));
  const r = norm(cross(f, [0, 1, 0]));
  const u = cross(r, f);
  const d = sub(p, cam.pos), z = dot(d, f);
  if (z <= 0.05) return null;
  const th = Math.tan((cam.fov * Math.PI) / 360);
  return [(dot(d, r) / (z * th * aspecto) + 1) / 2, (1 - dot(d, u) / (z * th)) / 2];
}

/**
 * @param {{x:number,z:number,altura:number,base?:number}[]} alvos personagens que precisam caber
 * @param {{tamanho?:string|number, yaw?:number, angulo?:string, x?:number, fov?:number, altura?:number, cabecaEm?:number}} o
 */
export function enquadrar(alvos, { tamanho = "medio", yaw = 0, angulo = "olho", x = 0.5, fov = 50, altura, cabecaEm } = {}) {
  if (!alvos?.length) throw new Error("enquadrar: precisa de pelo menos um alvo");
  const frac = typeof tamanho === "number" ? tamanho : TAMANHOS[tamanho];
  if (!frac) throw new Error(`tamanho "${tamanho}" desconhecido. Use: ${Object.keys(TAMANHOS).join(", ")}`);
  if (!(angulo in ANGULOS)) throw new Error(`ângulo "${angulo}" desconhecido. Use: ${Object.keys(ANGULOS).join(", ")}`);
  const cx = alvos.reduce((s, a) => s + a.x, 0) / alvos.length;
  const cz = alvos.reduce((s, a) => s + a.z, 0) / alvos.length;
  const cabecas = alvos.map((a) => ({ x: a.x, z: a.z, y: (a.base ?? 0) + a.altura * (1 - CABECA / 2), d: a.altura * CABECA }));
  const y0 = alvos.reduce((s, a) => s + (a.base ?? 0), 0) / alvos.length;
  const hMed = cabecas.reduce((s, c) => s + c.y, 0) / cabecas.length;
  const dCab = cabecas.reduce((s, c) => s + c.d, 0) / cabecas.length;
  // cabeça a 40% da altura do quadro (descida da legenda: o rosto fica acima de 0,62)
  const cabEm = cabecaEm ?? Math.min(0.44, 0.62 - frac * 0.6);
  const tv = Math.tan((fov * Math.PI) / 360), th = tv * ASPECTO;
  const yawR = (yaw * Math.PI) / 180;
  const fwd = [-Math.sin(yawR), 0, -Math.cos(yawR)];
  const el = typeof ANGULOS[angulo] === "number" ? (ANGULOS[angulo] * Math.PI) / 180 : null;
  const hCam = angulo === "baixo" ? y0 + 0.42 : altura ?? hMed - 0.25;
  const centroCab = [cx, hMed, cz];
  const lugar = (d) => {
    const dd = el === null ? d : d * Math.cos(el);
    const pos = [cx - fwd[0] * dd, el === null ? hCam : hMed + d * Math.sin(el), cz - fwd[2] * dd];
    const dir = sub(centroCab, pos), dh = Math.hypot(dir[0], dir[2]);
    const pitch = Math.atan2(dir[1], dh) - Math.atan((0.5 - cabEm) * 2 * tv);
    const yw = Math.atan2(dir[0], dir[2]) + Math.atan((x - 0.5) * 2 * th);
    const alvo = [pos[0] + Math.sin(yw) * Math.cos(pitch) * dh, pos[1] + Math.sin(pitch) * dh, pos[2] + Math.cos(yw) * Math.cos(pitch) * dh];
    return { pos, alvo, fov };
  };
  const cabe = (cam) => cabecas.every((c) => {
    const f = norm(sub(cam.alvo, cam.pos)), r = norm(cross(f, [0, 1, 0]));
    const e = projetar(cam, [c.x - r[0] * c.d * 0.55, c.y - r[1] * c.d * 0.55, c.z - r[2] * c.d * 0.55]);
    const d = projetar(cam, [c.x + r[0] * c.d * 0.55, c.y + r[1] * c.d * 0.55, c.z + r[2] * c.d * 0.55]);
    const topo = projetar(cam, [c.x, c.y + c.d * 0.6, c.z]);
    return e && d && topo && e[0] > 0.05 && d[0] < 0.95 && topo[1] > 0.04;
  });
  let dist = dCab / (2 * tv * frac), cam = lugar(dist);
  for (let i = 0; i < 60 && !cabe(cam); i++) { dist *= 1.05; cam = lugar(dist); }
  const r3 = (v) => v.map((n) => Math.round(n * 1000) / 1000);
  return { pos: r3(cam.pos), alvo: r3(cam.alvo), fov };
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2);
  const pega = (n, pad) => { const i = args.indexOf(`--${n}`); return i < 0 ? pad : args[i + 1]; };
  const i0 = args.indexOf("--alvos");
  const lista = [];
  for (let i = i0 + 1; i0 >= 0 && i < args.length && !args[i].startsWith("--"); i++) {
    const [xz, alt, base] = args[i].split(":");
    const [x, z] = xz.split(",").map(Number);
    lista.push({ x, z, altura: Number(alt), base: base ? Number(base) : 0 });
  }
  if (!lista.length) { console.error("uso: --alvos x,z:altura[:base] ... [--tamanho close|medio|inteiro|aberto] [--yaw graus] [--angulo olho|baixo|alto|topo] [--x 0.5] [--fov 50]"); process.exit(2); }
  const t = pega("tamanho", "medio");
  console.log(JSON.stringify(enquadrar(lista, { tamanho: Number.isNaN(Number(t)) ? t : Number(t), yaw: Number(pega("yaw", 0)), angulo: pega("angulo", "olho"), x: Number(pega("x", 0.5)), fov: Number(pega("fov", 50)) })));
}
