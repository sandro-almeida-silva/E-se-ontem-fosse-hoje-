// Poses puras (sem JSX): usadas pelo Personagem e pelo harness de qualidade (ferramentas/checar-membros.mjs).
// Rotação do braço = [x (frente/trás), y, z (abrir)] em radianos; z positivo abre o braço ESQUERDO e z negativo abre o DIREITO, aplicada no ombro, braço pendendo para -y.
export type Gesto = "coca" | "ombros" | "gesticula" | "reza" | "aplaude" | "bordar" | "digitar" | "apontar" | "esfregar" | "erguer" | "ouvido" | "pegar" | "rir" | "bracos_cruzados" | "dar" | "correr" | "celular" | "servir" | "parado";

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


export type Rot3 = [number, number, number];
export function bracosDe(gesto: Gesto, s: number, passo: number, riso: number): [Rot3, Rot3] {
  let bE: Rot3 = [-passo * 0.8 + Math.sin(s * 1.3) * 0.04, 0, 0.12];
  let bD: Rot3 = [passo * 0.8 + Math.sin(s * 1.1 + 1) * 0.04, 0, -0.12];
  if (gesto === "aplaude") { const ap = Math.abs(Math.sin(s * 8)); bE = [-1.3, -0.15 + ap * 0.5, 0.2 + ap * 0.2]; bD = [-1.3, 0.15 - ap * 0.5, -0.2 - ap * 0.2]; }
  if (gesto === "coca") { bD = [-0.15, 0, -(2.75 + Math.sin(s * 6) * 0.08)]; bE = [0, 0, 0.3]; }
  if (gesto === "ombros") { const l = 0.5 + Math.sin(s * 2.2) * 0.2; bE = [-0.3, 0, 1.2 + l * 0.3]; bD = [-0.3, 0, -(1.2 + l * 0.3)]; }
  if (gesto === "reza") { bE = [-1.1, 0.8, 0.15]; bD = [-1.1, -0.8, -0.15]; }
  if (gesto === "gesticula") { bD = [-1.0 + Math.sin(s * 3.1) * 0.35, 0.2, -(0.5 + Math.sin(s * 2.3) * 0.2)]; bE = [-0.7 + Math.sin(s * 2.6 + 1) * 0.3, -0.2, 0.55 + Math.cos(s * 2) * 0.15]; }
  if (gesto === "bordar") { bE = [-1.0 + Math.sin(s * 3) * 0.05, 0.5, 0.35]; bD = [-1.05 + Math.sin(s * 5) * 0.22, -0.5, -0.35]; }
  if (gesto === "digitar") { bE = [-1.25, 0.45, 0.35]; bD = [-1.15 + Math.sin(s * 9) * 0.12, -0.2, -0.3]; }
  if (gesto === "apontar") bD = [-2.0, 0, -0.3 + Math.sin(s * 2) * 0.05];
  if (gesto === "esfregar") bD = [-1.1 + Math.sin(s * 11) * 0.18, 0.3, -0.25 + Math.cos(s * 11) * 0.12];
  if (gesto === "esfregar") bE = [-1.0, -0.3, 0.3];
  if (gesto === "erguer") bD = [-2.3 + Math.sin(s * 1.5) * 0.08, 0, -0.2];
  if (gesto === "ouvido") bD = [-0.35, 0, 2.75 + Math.sin(s * 9) * 0.04];
  if (gesto === "pegar") bD = [-0.8 - Math.max(0, Math.sin(s * 1.6)) * 0.5, 0, -0.15];
  if (gesto === "dar") bD = [-1.4 + Math.sin(s * 2) * 0.1, 0, -0.1];
  if (gesto === "servir") bD = [-1.2, 0.2, -0.3 + Math.sin(s * 2) * 0.1];
  if (gesto === "celular") { bE = [-1.3, 0.5, 0.4]; bD = [-0.9 + Math.sin(s * 1.5) * 0.3, 0, -0.2]; }
  if (gesto === "bracos_cruzados") { bE = [-1.2, 0.9, 0.9]; bD = [-1.2, -0.9, -0.9]; }
  if (gesto === "rir") { bE = [-0.4, 0, 0.9 + riso * 4]; bD = [-1.0, 0, -0.5]; }
  if (gesto === "correr") { bE = [-passo * 1.3, 0, 0.2]; bD = [-2.3, 0, -0.15]; }

  return [bE, bD];
}
