// Interpolação idêntica à do validador (ferramentas/validar-planta.mjs).
// Se mudar aqui, mude lá: o que o validador aprovou é exatamente o que vai para a tela.
import type { Ator, Cena, PontoCamera, Vec2, Vec3 } from "./planta";

export const smootherstep = (t: number) => {
  const x = Math.min(1, Math.max(0, t));
  return x * x * x * (x * (6 * x - 15) + 10);
};

const lerp = (a: number, b: number, t: number) => a + (b - a) * t;
const lerp3 = (a: Vec3, b: Vec3, t: number): Vec3 => [lerp(a[0], b[0], t), lerp(a[1], b[1], t), lerp(a[2], b[2], t)];

export function cameraEm(pontos: PontoCamera[], t: number): Required<PontoCamera> {
  const fim = pontos[pontos.length - 1];
  const tc = Math.min(1, Math.max(0, t));
  for (let i = 0; i < pontos.length - 1; i++) {
    const a = pontos[i];
    const b = pontos[i + 1];
    if (tc <= b.t) {
      const u = smootherstep((tc - a.t) / (b.t - a.t || 1));
      return { t: tc, pos: lerp3(a.pos, b.pos, u), alvo: lerp3(a.alvo, b.alvo, u), fov: lerp(a.fov, b.fov, u), roll: lerp(a.roll ?? 0, b.roll ?? 0, u) };
    }
  }
  return { t: tc, pos: fim.pos, alvo: fim.alvo, fov: fim.fov, roll: fim.roll ?? 0 };
}

export function caminhoDe(a: Ator): Vec2[] {
  return [a.de, ...(a.rota ?? []), a.ate ?? a.de];
}
export function comprimentoCaminho(a: Ator): number {
  const c = caminhoDe(a); let L = 0;
  for (let i = 1; i < c.length; i++) L += Math.hypot(c[i][0] - c[i - 1][0], c[i][1] - c[i - 1][1]);
  return L;
}
// fração andada (0 a 1) no instante t, dentro da janela "anda" (padrão: a cena toda)
export function fracaoAndada(a: Ator, t: number): number {
  const [t0, t1] = a.anda ?? [0, 1];
  return smootherstep((t - t0) / Math.max(1e-6, t1 - t0));
}
export function posAtor(a: Ator, t: number): Vec2 {
  const c = caminhoDe(a);
  const L = comprimentoCaminho(a);
  if (L < 1e-6) return [c[0][0], c[0][1]];
  let d = fracaoAndada(a, t) * L;
  for (let i = 1; i < c.length; i++) {
    const seg = Math.hypot(c[i][0] - c[i - 1][0], c[i][1] - c[i - 1][1]);
    if (d <= seg || i === c.length - 1) { const u = seg > 0 ? Math.min(1, d / seg) : 1; return [lerp(c[i - 1][0], c[i][0], u), lerp(c[i - 1][1], c[i][1], u)]; }
    d -= seg;
  }
  return c[c.length - 1];
}

// Objeto animado: posição/rotação pelas posições-chave (suavizadas); dentro do trecho "mao" ele some da cena e vai na mão do ator
export function objetoEm(o: { centro: Vec2; rotacao?: number }, base: number, mov: { quadros?: { t: number; centro: Vec2; base?: number; rotacao?: number }[]; mao?: { ator: string; t: [number, number] } | { ator: string; t: [number, number] }[] } | undefined, t: number): { centro: Vec2; base: number; rotacao: number; naMao?: string } {
  const r0 = { centro: o.centro, base, rotacao: o.rotacao ?? 0 };
  if (!mov) return r0;
  for (const m of mov.mao ? (Array.isArray(mov.mao) ? mov.mao : [mov.mao]) : []) if (t >= m.t[0] && t < m.t[1]) return { ...r0, naMao: m.ator };
  const q = mov.quadros ?? [];
  if (!q.length) return r0;
  const k = q.map((p) => ({ t: p.t, centro: p.centro, base: p.base ?? base, rotacao: p.rotacao ?? r0.rotacao }));
  if (t <= k[0].t) return k[0];
  for (let i = 1; i < k.length; i++) if (t <= k[i].t) {
    const u = smootherstep((t - k[i - 1].t) / Math.max(1e-6, k[i].t - k[i - 1].t));
    return { centro: [lerp(k[i - 1].centro[0], k[i].centro[0], u), lerp(k[i - 1].centro[1], k[i].centro[1], u)], base: lerp(k[i - 1].base, k[i].base, u), rotacao: lerp(k[i - 1].rotacao, k[i].rotacao, u) };
  }
  return k[k.length - 1];
}

// Respiração de câmera: ±2 cm no máximo (cabe na folga de 30 cm que o validador exige).
export function respiracao(segundos: number, semente: number): Vec3 {
  const s = semente * 1.7;
  return [
    0.012 * Math.sin(segundos * 0.9 + s) + 0.006 * Math.sin(segundos * 2.1 + s * 2),
    0.01 * Math.sin(segundos * 0.7 + s * 3),
    0.012 * Math.cos(segundos * 0.8 + s),
  ];
}

export interface Linha {
  cena: Cena;
  inicio: number; // quadro
  quadros: number;
}

export function linhaDoTempo(cenas: Cena[], fps: number): Linha[] {
  let q = 0;
  return cenas.map((cena) => {
    const quadros = Math.round(cena.duracao * fps);
    const l = { cena, inicio: q, quadros };
    q += quadros;
    return l;
  });
}
