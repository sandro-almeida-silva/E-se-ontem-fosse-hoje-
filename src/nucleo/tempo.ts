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

export function posAtor(a: Ator, t: number): Vec2 {
  const ate = a.ate ?? a.de;
  const u = smootherstep(t);
  return [lerp(a.de[0], ate[0], u), lerp(a.de[1], ate[1], u)];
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
