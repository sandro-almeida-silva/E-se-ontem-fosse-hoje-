// Poses puras (sem JSX): usadas pelo Personagem e pelo harness de qualidade (ferramentas/checar-membros.mjs).
// Rotação do braço = [x (frente/trás), y, z (abrir)] em radianos; z positivo abre o braço ESQUERDO e z negativo abre o DIREITO, aplicada no ombro, braço pendendo para -y.
export type Gesto = "coca" | "ombros" | "gesticula" | "reza" | "aplaude" | "bordar" | "digitar" | "apontar" | "esfregar" | "erguer" | "ouvido" | "pegar" | "rir" | "bracos_cruzados" | "dar" | "correr" | "celular" | "servir" | "carregar" | "parado";

export function gestoDe(acao = ""): Gesto {
  const a = acao.toLowerCase();
  if (/aplaude|comemora|vibra|bate palmas/.test(a)) return "aplaude";
  if (/coça|coca/.test(a)) return "coca";
  if (/ombros/.test(a)) return "ombros";
  if (/agradece|reza|junta as mãos/.test(a)) return "reza";
  if (/borda|costura|agulha|croch/.test(a)) return "bordar";
  if (/digita|toca na tela|aperta o bot|paga|pix|rola a tela|escreve/.test(a)) return "digitar";
  if (/aponta|mostra o papel|ergue o papel/.test(a)) return "apontar";
  if (/gesticula|explica|zomba|pede dinheiro|em pânico|espantad/.test(a)) return "gesticula";
  if (/esfreg|escova|lixa|mexe/.test(a)) return "esfregar";
  if (/ouvido|unha|bate/.test(a)) return "ouvido";
  if (/ergue|contra o|gira|levanta/.test(a)) return "erguer";
  if (/corre|dispara/.test(a)) return "correr";
  if (/cruza|encolhe/.test(a)) return "bracos_cruzados";
  if (/\bri(ndo|r)?\b|gargalh/.test(a)) return "rir";
  if (/celular|foto/.test(a)) return "celular";
  if (/dá|da um|oferece/.test(a)) return "dar";
  if (/serve|despeja/.test(a)) return "servir";
  if (/pega|arruma|ajeita|alisa|puxa|empilha|tira|abre|pousa|troca|joga|solta|leva|separa/.test(a)) return "pegar";
  return "parado";
}

export function objetoNaMao(acao = ""): "garrafa" | "pao" | "caixinha" | "escova" | "carne" | "lanterna" | "celular" | "papel" | "bordado" | null {
  const a = acao.toLowerCase();
  if (/celular|pix|digita|tela|foto|mensagem/.test(a)) return "celular";
  if (/papel|pergunta/.test(a)) return "papel";
  if (/borda|toalha|croch/.test(a)) return "bordado";
  if (/carne|escumadeira|prato/.test(a)) return "carne";
  if (/lanterna/.test(a)) return "lanterna";
  if (/pão|pao/.test(a)) return "pao";
  if (/caixinha/.test(a)) return "caixinha";
  if (/escova/.test(a)) return "escova";
  if (/garrafa|vazia|trincad|leite|vidro/.test(a)) return "garrafa";
  return null;
}


import type { Forma } from "../../nucleo/planta";

// Medidas do corpo compartilhadas pelo render, pelo harness de membros e pelo calculo de posição das mãos.
export interface Medidas { R: number; HH: number; cabecaR: number; troncoA: number; bracoL: number; pernaL: number; cintura: [number, number]; ombroX: number; abre: number }
export function medidasDe(f: { tipo: string; altura: number; raio: number }, forma: Forma = {}): Medidas {
  const crianca = f.tipo === "crianca";
  const B = crianca ? { torso: 0.85, legs: 1.0 } : { torso: 1.1, legs: 1.4 };
  const HH = f.altura / (1 + B.torso + B.legs);
  const cintura: [number, number] = forma.corpo === "barril" ? [1.0, 0.95] : forma.corpo === "magro" ? [0.78, 0.82] : [0.95, 0.72];
  return { R: f.raio, HH, cabecaR: HH * 0.52 * (forma.cabeca ?? 1), troncoA: HH * B.torso, bracoL: HH * 1.05 * (forma.bracos ?? 1), pernaL: HH * B.legs, cintura, ombroX: f.raio * Math.max(0.62, cintura[1] + 0.02), abre: Math.max(0, f.raio * cintura[0] - 0.245) * 2.2 };
}

// Cotovelo: dobra do antebraço para a frente (rad, >= 0). O antebraço gira em [-dobra, 0, 0] dentro do braço.
export const VELOC: Record<string, number> = { lento: 0.7, nervoso: 1.4, saltitante: 1.2, mole: 0.8, firme: 1 };
export const tempoDe = (s0: number, ritmo = "firme") => s0 * (VELOC[ritmo] ?? 1) + 0.22 * Math.sin(s0 * 0.9) + 0.1 * Math.sin(s0 * 2.3 + 1);
export function cotoveloDe(gesto: Gesto, s0: number, ritmo = "firme"): [number, number] {
  const s = tempoDe(s0, ritmo);
  const r = 0.14;
  let e = r + Math.sin(s * 1.3) * 0.05, d = r + Math.sin(s * 1.1 + 1) * 0.05;
  switch (gesto) {
    case "aplaude": e = d = 0.7 + Math.abs(Math.sin(s * 8)) * 0.3; break;
    case "coca": d = 1.5; e = 0.3; break;
    case "ombros": e = d = 0.9; break;
    case "reza": e = d = 1.25; break;
    case "gesticula": d = 0.9 + Math.sin(s * 3.1 + 0.8) * 0.45; e = 0.8 + Math.sin(s * 2.6 + 1.5) * 0.4; break;
    case "bordar": e = 0.95; d = 1.0 + Math.sin(s * 5) * 0.15; break;
    case "digitar": e = 1.0; d = 1.1 + Math.sin(s * 9) * 0.1; break;
    case "apontar": d = 0.12; break;
    case "esfregar": d = 0.8 + Math.sin(s * 11) * 0.2; e = 0.9; break;
    case "erguer": d = 0.35; break;
    case "ouvido": d = 1.6; break;
    case "pegar": d = 0.55 + Math.max(0, Math.sin(s * 1.6)) * 0.4; break;
    case "dar": d = 0.4; break;
    case "carregar": d = 1.0; break;
    case "servir": d = 0.8; break;
    case "celular": e = 1.1; d = 1.2 + Math.sin(s * 1.5) * 0.15; break;
    case "bracos_cruzados": e = d = 1.25; break;
    case "rir": e = 0.8; d = 0.9; break;
    case "correr": e = d = 1.3; break;
  }
  return [Math.max(0, e), Math.max(0, d)];
}

// Ponto do braço (fr de 0 a 1 ao longo do comprimento) no espaço do ombro, com cotovelo no meio.
export function pontoBraco(M: number[][], dobra: number, comp: number, fr: number): [number, number, number] {
  const mv = (A: number[][], v: number[]) => A.map((r) => r[0] * v[0] + r[1] * v[1] + r[2] * v[2]) as [number, number, number];
  if (fr <= 0.5) return mv(M, [0, -comp * fr, 0]);
  const c = mv(M, [0, -comp * 0.5, 0]);
  // direção do antebraço: rotação -dobra em x aplicada a (0,-1,0) = (0, -cos, +sin)... em x: y' = y cos - z sin, z' = y sin + z cos com θ=-dobra
  const th = -dobra;
  const dl = [0, -Math.cos(th), -Math.sin(th)];
  const d = mv(M, dl.map((x) => x * comp * (fr - 0.5)));
  return [c[0] + d[0], c[1] + d[1], c[2] + d[2]];
}

export type Rot3 = [number, number, number];
export function bracosDe(gesto: Gesto, s0: number, passo: number, riso: number, ritmo = "firme", abre = 0): [Rot3, Rot3] {
  // tempo deformado: o movimento acelera e freia em vez de girar em velocidade constante (menos robótico)
  const s = tempoDe(s0, ritmo);
  let bE: Rot3 = [-passo * 0.8 + Math.sin(s * 1.3) * 0.12, 0, 0.12 + abre + Math.max(0, Math.sin(s * 0.9)) * 0.12];
  let bD: Rot3 = [passo * 0.8 + Math.sin(s * 1.1 + 1) * 0.12, 0, -0.12 - abre - Math.max(0, Math.sin(s * 0.8 + 2)) * 0.12];
  if (gesto === "aplaude") { const ap = Math.abs(Math.sin(s * 8)); bE = [-1.3, -0.15 + ap * 0.5, 0.2 + ap * 0.2]; bD = [-1.3, 0.15 - ap * 0.5, -0.2 - ap * 0.2]; }
  if (gesto === "coca") { bD = [-0.15, 0, -(2.75 + Math.sin(s * 6) * 0.08)]; bE = [0, 0, 0.3]; }
  if (gesto === "ombros") { const l = 0.5 + Math.sin(s * 2.2) * 0.2; bE = [-0.3, 0, 1.2 + l * 0.3]; bD = [-0.3, 0, -(1.2 + l * 0.3)]; }
  if (gesto === "reza") { bE = [-1.1, 0.8, 0.15]; bD = [-1.1, -0.8, -0.15]; }
  if (gesto === "gesticula") { bD = [-1.1 + Math.sin(s * 3.1) * 0.55, 0.2, -(0.55 + Math.sin(s * 2.3) * 0.3)]; bE = [-0.8 + Math.sin(s * 2.6 + 1) * 0.5, -0.2, 0.6 + Math.cos(s * 2) * 0.25]; }
  if (gesto === "bordar") { bE = [-1.0 + Math.sin(s * 3) * 0.05, 0.5, 0.35]; bD = [-1.05 + Math.sin(s * 5) * 0.22, -0.5, -0.35]; }
  if (gesto === "digitar") { bE = [-1.25, 0.45, 0.35]; bD = [-1.15 + Math.sin(s * 9) * 0.12, -0.2, -0.3]; }
  if (gesto === "apontar") bD = [-2.0, 0, -0.3 + Math.sin(s * 2) * 0.05];
  if (gesto === "esfregar") bD = [-1.1 + Math.sin(s * 11) * 0.18, 0.3, -0.25 + Math.cos(s * 11) * 0.12];
  if (gesto === "esfregar") bE = [-1.0, -0.3, 0.3];
  if (gesto === "erguer") bD = [-2.3 + Math.sin(s * 1.5) * 0.08, 0, -0.2];
  if (gesto === "ouvido") bD = [-0.35, 0, 2.75 + Math.sin(s * 9) * 0.04];
  if (gesto === "pegar") bD = [-0.8 - Math.max(0, Math.sin(s * 1.6)) * 0.5, 0, -0.15];
  if (gesto === "carregar") bD = [-0.55 + Math.sin(s * 2) * 0.04, 0, -0.18 - abre];
  if (gesto === "dar") bD = [-1.4 + Math.sin(s * 2) * 0.1, 0, -0.1];
  if (gesto === "servir") bD = [-1.2, 0.2, -0.3 + Math.sin(s * 2) * 0.1];
  if (gesto === "celular") { bE = [-1.3, 0.5, 0.4]; bD = [-0.9 + Math.sin(s * 1.5) * 0.3, 0, -0.2]; }
  if (gesto === "bracos_cruzados") { bE = [-1.2, 0.9, 0.9]; bD = [-1.2, -0.9, -0.9]; }
  if (gesto === "rir") { bE = [-0.4, 0, 0.9 + riso * 4]; bD = [-1.0, 0, -0.5]; }
  if (gesto === "correr") { bE = [-passo * 1.3, 0, 0.2]; bD = [-2.3, 0, -0.15]; }

  return [bE, bD];
}
