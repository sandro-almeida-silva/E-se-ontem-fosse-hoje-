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
  sequencia?: { t: number; acao: string; expressao?: string; olhar?: string }[];
  // expressão do rosto (src/biblioteca/personagens/rosto.ts) e para onde os olhos olham: "camera", "baixo", "cima", "esquerda", "direita" ou id de outro ator
  expressao?: string;
  olhar?: string;
  // caminho com vários pontos (de -> rota... -> ate) e janela da caminhada no tempo da cena (0 a 1)
  rota?: Vec2[];
  anda?: [number, number];
  olhaPara?: string | Vec2; // vira para outro ator (id) ou ponto, em vez da câmera
}

// Objeto que se mexe na cena: posições-chave no tempo (0 a 1) e, opcionalmente, um trecho em que vai na mão de alguém
export interface MovObjeto {
  quadros?: { t: number; centro: Vec2; base?: number; rotacao?: number }[];
  mao?: { ator: string; t: [number, number] } | { ator: string; t: [number, number] }[];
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
  objetosMov?: Record<string, MovObjeto>;
}

export interface Planta {
  quadro?: { faixaLegenda?: Vec2 };
  personagens: Record<string, FichaPersonagem>;
  cenarios: Record<string, Cenario>;
  cenas: Cena[];
}

// Camada de direção de arte do episódio (episodio.json): o que a planta não descreve.
// Silhueta e jeito próprios de cada personagem (sem isto todos saem do mesmo molde)
export interface Forma {
  cabeca?: number; // escala da cabeça (1 = padrão)
  corpo?: "pera" | "barril" | "magro"; // formato do tronco
  bracos?: number; // escala do comprimento dos braços
  cabelo?: "calvo" | "coque" | "topete" | "trancas" | "cacho" | "franja" | "curto";
  olhos?: "oval" | "grande" | "pequeno" | "semi";
  sobrancelha?: "grossa" | "fina" | "arqueada";
  extras?: ("oculos" | "bigode" | "barba" | "sardas" | "bochechas" | "rugas" | "laco")[];
  ritmo?: "lento" | "nervoso" | "saltitante" | "mole" | "firme"; // como se move
  curvado?: number; // inclinação do tronco para a frente (rad)
}

export interface Visual {
  forma?: Forma;
  pele: string;
  roupa: string;
  assinatura: string; // cor-assinatura
  cabelo?: string;
  acessorio?: "lenco" | "touca" | "chapeu" | "xale" | "fone" | "bone" | "nenhum";
  calca?: string;
}

export type Luz = "madrugada" | "amanhecer" | "sol_duro" | "fria" | "dourado" | "nublado";
export type Transicao = "corte" | "wipe" | "match" | "glitch" | "chicote" | "zoom";

export interface Episodio {
  titulo: string;
  fps: number;
  roteiro: string[]; // uma frase por linha, na ordem do campo "frase" das cenas
  narracao?: string; // arquivo de áudio dentro da pasta do episódio
  trilha?: string;
  trilhaVolumeDb?: number;
  tempos?: { palavra: string; inicio: number; fim: number }[]; // tempos reais da voz (segundos); sem eles, distribui pelo tamanho das palavras
  visual: Record<string, Visual>;
  cenas: Record<string, { luz: Luz; transicao?: Transicao; textos?: Record<string, string>; etiqueta?: string; telas?: Record<string, string>; telaCheia?: string; tremor?: boolean }>;
  objetos?: Record<string, { cor?: string; texto?: string }>;
}
