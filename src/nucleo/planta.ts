// Tipos da planta (contrato único entre skill, validador e motor).
// A planta é a ÚNICA fonte de posição, tamanho e câmera. O motor nunca inventa coordenada.

export type Vec3 = [number, number, number];
export type Vec2 = [number, number];

export interface FichaPersonagem {
  tipo: string;
  altura: number;
  raio: number;
}

export interface Objeto {
  id: string;
  tipo?: string;
  centro: Vec2;
  tamanho: Vec3; // [largura X, profundidade Z, altura]
  rotacao?: number; // graus em Y
  sobre?: string;
  base?: number;
  assento?: number;
}

export interface Cenario {
  limites: { x: Vec2; z: Vec2 };
  alturaTeto?: number;
  externo?: boolean;
  paredes?: { de: Vec2; ate: Vec2; espessura?: number; altura?: number }[];
  objetos: Objeto[];
}

export interface Ator {
  id: string;
  de: Vec2;
  ate?: Vec2;
  pose?: "em pé" | "sentado";
  assento?: string;
  acao?: string;
  // vários gestos na mesma cena: a ação ativa é a última com t <= progresso (0 a 1)
  sequencia?: { t: number; acao: string }[];
}

export interface PontoCamera {
  t: number;
  pos: Vec3;
  alvo: Vec3;
  fov: number;
  roll?: number;
}

export interface Hud {
  id: string;
  caixa: [number, number, number, number];
}

export interface Cena {
  n: number;
  frase: number;
  cenario: string;
  escala: "aberto" | "medio" | "close" | "detalhe";
  duracao: number;
  principal?: string;
  foco?: string;
  acaoNarrada?: string;
  atores: Ator[];
  visiveis?: string[];
  objetosVisiveis?: string[];
  hud?: Hud[];
  camera: { pontos: PontoCamera[] };
}

export interface Planta {
  quadro?: { faixaLegenda?: Vec2 };
  personagens: Record<string, FichaPersonagem>;
  cenarios: Record<string, Cenario>;
  cenas: Cena[];
}

// Camada de direção de arte do episódio (episodio.json): o que a planta não descreve.
export interface Visual {
  pele: string;
  roupa: string;
  assinatura: string; // cor-assinatura
  cabelo?: string;
  acessorio?: "lenco" | "touca" | "chapeu" | "xale" | "fone" | "bone" | "nenhum";
  calca?: string;
}

export type Luz = "madrugada" | "amanhecer" | "sol_duro" | "fria" | "dourado" | "nublado";
export type Transicao = "corte" | "wipe" | "match" | "glitch";

export interface Episodio {
  titulo: string;
  fps: number;
  roteiro: string[]; // uma frase por linha, na ordem do campo "frase" das cenas
  narracao?: string; // arquivo de áudio dentro da pasta do episódio
  trilha?: string;
  trilhaVolumeDb?: number;
  tempos?: { palavra: string; inicio: number; fim: number }[]; // tempos reais da voz (segundos); sem eles, distribui pelo tamanho das palavras
  visual: Record<string, Visual>;
  cenas: Record<string, { luz: Luz; transicao?: Transicao; textos?: Record<string, string>; etiqueta?: string; telas?: Record<string, string> }>;
  objetos?: Record<string, { cor?: string; texto?: string }>;
}
