// Expressões faciais (puras, sem JSX): cada expressão vira sobrancelha, olhos e boca.
// Usadas pelo Personagem e pelas regras de cena (docs/regras-de-cena.md). O padrão é simpático, nunca bravo.
export type Expressao =
  | "simpatica" | "alegre" | "rindo" | "debochada" | "calma" | "concentrada" | "curiosa" | "desconfiada"
  | "preocupada" | "apavorada" | "surpresa" | "brava" | "aliviada" | "orgulhosa" | "envergonhada" | "travada" | "triste";
export const EXPRESSOES: Expressao[] = ["simpatica", "alegre", "rindo", "debochada", "calma", "concentrada", "curiosa", "desconfiada", "preocupada", "apavorada", "surpresa", "brava", "aliviada", "orgulhosa", "envergonhada", "travada", "triste"];

export type Boca = "sorriso" | "sorrisao" | "aberta" | "o" | "reta" | "tremida" | "lado" | "triste";
export interface Rosto {
  // sobrancelha: altura extra (em raios da cabeça) e inclinação do lado de dentro (+ sobe = preocupado; - desce = bravo), por lado [esq, dir]
  sobAltura: [number, number];
  sobDentro: [number, number];
  olhoAbertura: number; // 1 = normal, <1 pálpebra baixa, >1 arregalado
  olhoBranco: boolean; // anel branco com pupila (susto, espanto)
  olhoRiso: boolean; // olhos em "> <" (gargalhada)
  boca: Boca;
  bochecha: number; // 0 a 1: rubor
  suor: boolean;
}

const R = (p: Partial<Rosto>): Rosto => ({ sobAltura: [0, 0], sobDentro: [0.12, 0.12], olhoAbertura: 1, olhoBranco: false, olhoRiso: false, boca: "sorriso", bochecha: 0, suor: false, ...p });

export const ROSTOS: Record<Expressao, Rosto> = {
  simpatica: R({}),
  alegre: R({ sobAltura: [0.05, 0.05], sobDentro: [0.15, 0.15], boca: "sorrisao", bochecha: 0.5 }),
  rindo: R({ sobAltura: [0.07, 0.07], sobDentro: [0.2, 0.2], olhoRiso: true, boca: "aberta", bochecha: 0.8 }),
  debochada: R({ sobAltura: [0.1, -0.02], sobDentro: [0.25, -0.15], olhoAbertura: 0.75, boca: "lado" }),
  calma: R({ sobDentro: [0.08, 0.08], olhoAbertura: 0.55, boca: "sorriso" }),
  concentrada: R({ sobAltura: [-0.03, -0.03], sobDentro: [-0.08, -0.08], olhoAbertura: 0.8, boca: "reta" }),
  curiosa: R({ sobAltura: [0.1, 0.02], sobDentro: [0.2, 0.05], olhoAbertura: 1.1, boca: "o" }),
  desconfiada: R({ sobAltura: [0.08, -0.04], sobDentro: [0.1, -0.2], olhoAbertura: 0.55, boca: "lado" }),
  preocupada: R({ sobAltura: [0.06, 0.06], sobDentro: [0.45, 0.45], olhoAbertura: 1.05, boca: "triste" }),
  apavorada: R({ sobAltura: [0.14, 0.14], sobDentro: [0.5, 0.5], olhoBranco: true, boca: "tremida", suor: true }),
  surpresa: R({ sobAltura: [0.14, 0.14], sobDentro: [0.15, 0.15], olhoBranco: true, boca: "o" }),
  brava: R({ sobAltura: [-0.04, -0.04], sobDentro: [-0.45, -0.45], olhoAbertura: 0.8, boca: "reta" }),
  aliviada: R({ sobAltura: [0.04, 0.04], sobDentro: [0.3, 0.3], olhoAbertura: 0.6, boca: "sorrisao", bochecha: 0.3 }),
  orgulhosa: R({ sobAltura: [0.06, 0.06], sobDentro: [0.05, 0.05], olhoAbertura: 0.6, boca: "sorrisao", bochecha: 0.4 }),
  envergonhada: R({ sobAltura: [0.05, 0.05], sobDentro: [0.35, 0.35], olhoAbertura: 0.85, boca: "sorriso", bochecha: 1 }),
  travada: R({ sobAltura: [0.12, 0.12], sobDentro: [0.3, 0.3], olhoBranco: true, boca: "reta", suor: true }),
  triste: R({ sobAltura: [0.02, 0.02], sobDentro: [0.5, 0.5], olhoAbertura: 0.8, boca: "triste" }),
};

// Expressão quando a planta não declara uma: deduzida da ação, sempre caindo no simpático (nunca bravo por padrão)
export function expressaoDe(acao = "", gesto = ""): Expressao {
  const a = acao.toLowerCase();
  if (gesto === "rir" || /\bri\b|rindo|gargalh/.test(a)) return "rindo";
  if (/susto|tremendo|assusta|pálid|palid|pânico|panico/.test(a)) return "apavorada";
  if (/espanta|surpres/.test(a)) return "surpresa";
  if (/zomba|debocha/.test(a)) return "debochada";
  if (/desconfia|vigia/.test(a)) return "desconfiada";
  if (/comemora|aplaude|palmas|vibra/.test(a)) return "alegre";
  if (/borda|costura|digita|escreve|lê/.test(a)) return "concentrada";
  return "simpatica";
}
