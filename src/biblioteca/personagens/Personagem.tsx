// Personagem cartoon com contorno de tinta. Proporções vêm da ficha da planta (altura e raio);
// cores e acessório vêm do episodio.json. A ação narrada vira animação pelo verbo do campo "acao".
import React from "react";
import type { FichaPersonagem, Visual } from "../../nucleo/planta";
import { Peca, PALETA } from "../estilo";

export interface PersonagemProps {
  ficha: FichaPersonagem;
  visual: Visual;
  acao?: string;
  sentado?: boolean;
  alturaAssento?: number;
  segundos: number;
  andando: number; // distância andada (m), para o ciclo das pernas
  velocidade: number; // m/s
  semente: number;
}

type Gesto = "esfregar" | "erguer" | "ouvido" | "pegar" | "rir" | "bracos_cruzados" | "dar" | "correr" | "celular" | "servir" | "parado";

function gestoDe(acao = ""): Gesto {
  const a = acao.toLowerCase();
  if (/esfreg|escova|lixa|mexe/.test(a)) return "esfregar";
  if (/ouvido|unha|bate/.test(a)) return "ouvido";
  if (/ergue|contra o|gira|levanta/.test(a)) return "erguer";
  if (/corre|dispara/.test(a)) return "correr";
  if (/cruza/.test(a)) return "bracos_cruzados";
  if (/\bri(ndo|r)?\b|gargalh/.test(a)) return "rir";
  if (/celular|foto/.test(a)) return "celular";
  if (/dá|da um|oferece/.test(a)) return "dar";
  if (/serve|despeja/.test(a)) return "servir";
  if (/pega|arruma|empilha|tira|abre|pousa|troca|joga|solta|leva|separa/.test(a)) return "pegar";
  return "parado";
}

function objetoNaMao(acao = ""): "garrafa" | "pao" | "caixinha" | "escova" | "carne" | "lanterna" | null {
  const a = acao.toLowerCase();
  if (/carne|escumadeira|prato/.test(a)) return "carne";
  if (/lanterna/.test(a)) return "lanterna";
  if (/pão|pao/.test(a)) return "pao";
  if (/caixinha/.test(a)) return "caixinha";
  if (/escova/.test(a)) return "escova";
  if (/garrafa|vazia|trincad|leite|vidro/.test(a)) return "garrafa";
  return null;
}

const Braco: React.FC<{ lado: 1 | -1; ombro: [number, number, number]; comp: number; rot: [number, number, number]; cor: string; pele: string; mao?: React.ReactNode }> = ({ lado, ombro, comp, rot, cor, pele, mao }) => (
  <group position={ombro} rotation={rot}>
    <Peca geo="capsula" args={[comp * 0.16, comp * 0.62]} pos={[0, -comp * 0.45, 0]} cor={cor} contorno={0.8} />
    <group position={[0, -comp * 0.95, 0]}>
      <Peca geo="esfera" args={[comp * 0.15]} cor={pele} contorno={0.8} />
      {mao && <group position={[lado * 0.0, -0.02, 0.03]}>{mao}</group>}
    </group>
  </group>
);

export const Personagem: React.FC<PersonagemProps> = ({ ficha, visual, acao, sentado, alturaAssento = 0.45, segundos, andando, velocidade, semente }) => {
  const H = ficha.altura;
  const R = ficha.raio;
  const gesto = gestoDe(acao);
  const crianca = ficha.tipo === "crianca";
  const cabecaR = H * (crianca ? 0.13 : 0.105);
  const pernaL = H * (crianca ? 0.38 : 0.44);
  const troncoA = H * 0.33;
  const bracoL = H * 0.34;
  const s = segundos + semente * 0.73;

  // ciclo de passada pela distância andada: o pé nunca "patina" no chão
  const fase = (andando / (pernaL * 1.25)) * Math.PI;
  const passo = velocidade > 0.05 ? Math.sin(fase) * Math.min(0.7, 0.3 + velocidade * 0.25) : 0;
  const quique = velocidade > 0.05 ? Math.abs(Math.sin(fase)) * 0.03 : 0;
  const respira = 1 + Math.sin(s * 2.2) * 0.012;
  const riso = gesto === "rir" ? Math.sin(s * 18) * 0.04 : 0;

  const quadrilY = sentado ? alturaAssento + 0.05 : pernaL + quique;
  const ombroY = troncoA * 0.92;

  // braços: rotação [x (frente/trás), y, z (abrir)]
  let bE: [number, number, number] = [-passo * 0.8 + Math.sin(s * 1.3) * 0.04, 0, 0.12];
  let bD: [number, number, number] = [passo * 0.8 + Math.sin(s * 1.1 + 1) * 0.04, 0, -0.12];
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

  const item = objetoNaMao(acao);
  const mao =
    item === "garrafa" ? (
      <group position={[0, -0.12, 0]}>
        <Peca geo="cilindro" args={[0.04, 0.045, 0.2]} cor={PALETA.vidro} contorno={0.6} />
        <Peca geo="cilindro" args={[0.02, 0.035, 0.08]} pos={[0, 0.13, 0]} cor={PALETA.vidro} contorno={0.6} />
      </group>
    ) : item === "pao" ? (
      <Peca geo="capsula" args={[0.05, 0.32]} rot={[0, 0, Math.PI / 2]} pos={[0, -0.05, 0.05]} cor="#d99a4e" />
    ) : item === "caixinha" ? (
      <Peca geo="caixa" args={[0.07, 0.19, 0.07]} pos={[0, -0.1, 0]} cor="#f3f1ea" contorno={0.6} />
    ) : item === "carne" ? (
      <Peca geo="caixa" args={[0.12, 0.06, 0.09]} pos={[0, -0.05, 0.02]} rot={[0.3, 0.5, 0]} cor="#b9672f" contorno={0.6} />
    ) : item === "lanterna" ? (
      <group position={[0, -0.05, 0.03]}>
        <Peca geo="cilindro" args={[0.03, 0.035, 0.16]} cor="#2f343a" contorno={0.6} />
        <Peca geo="cilindro" args={[0.045, 0.03, 0.04]} pos={[0, 0.09, 0]} cor="#ffe9a8" emissivo="#ffd36b" contorno={0.3} />
      </group>
    ) : item === "escova" ? (
      <Peca geo="caixa" args={[0.03, 0.22, 0.05]} pos={[0, -0.1, 0.02]} cor={PALETA.madeira} contorno={0.6} />
    ) : null;

  const pernaRot = (lado: 1 | -1): [number, number, number] => (sentado ? [-Math.PI / 2, 0, 0] : [lado * passo, 0, 0]);

  return (
    <group>
      {/* pernas */}
      {[-1, 1].map((lado) => (
        <group key={lado} position={[lado * R * 0.38, quadrilY, 0]} rotation={pernaRot(lado as 1 | -1)}>
          <Peca geo="capsula" args={[R * 0.24, pernaL * 0.62]} pos={[0, -pernaL * 0.45, 0]} cor={visual.calca ?? "#3c4a63"} />
          <Peca geo="caixa" args={[R * 0.42, 0.08, R * 0.75]} pos={[0, -pernaL * 0.95, R * 0.16]} cor="#2b2420" />
        </group>
      ))}
      {sentado &&
        [-1, 1].map((lado) => (
          <Peca key={"c" + lado} geo="capsula" args={[R * 0.24, alturaAssento * 0.7]} pos={[lado * R * 0.38, alturaAssento * 0.48, pernaL * 0.88]} cor={visual.calca ?? "#3c4a63"} />
        ))}
      {/* tronco */}
      <group position={[0, quadrilY, 0]} rotation={[gesto === "correr" ? 0.25 : riso * 2, 0, 0]} scale={[respira, respira, respira]}>
        <Peca geo="capsula" args={[R * 0.82, troncoA * 0.55]} pos={[0, troncoA * 0.48, 0]} esc={[1, 1, 0.78]} cor={visual.roupa} />
        {visual.acessorio === "xale" && <Peca geo="capsula" args={[R * 0.88, troncoA * 0.08]} pos={[0, troncoA * 0.74, 0]} esc={[1, 1, 0.8]} cor={visual.assinatura} />}
        {visual.acessorio === "fone" && <Peca geo="cilindro" args={[R * 0.42, R * 0.42, 0.05]} pos={[0, troncoA * 1.05, 0]} cor={visual.assinatura} />}
        {/* avental ou faixa com a cor de assinatura */}
        <Peca geo="caixa" args={[R * 1.1, troncoA * 0.7, 0.02]} pos={[0, troncoA * 0.32, R * 0.62]} cor={visual.assinatura === visual.roupa ? "#ffffff" : visual.assinatura} contorno={0.5} />
        <Braco lado={-1} ombro={[-R * 0.86, ombroY, 0]} comp={bracoL} rot={bE} cor={visual.roupa} pele={visual.pele} />
        <Braco lado={1} ombro={[R * 0.86, ombroY, 0]} comp={bracoL} rot={bD} cor={visual.roupa} pele={visual.pele} mao={mao} />
        {/* cabeça */}
        <group position={[0, troncoA + cabecaR * 0.95, 0]} rotation={[gesto === "ouvido" ? 0 : Math.sin(s * 0.9) * 0.05, gesto === "ouvido" ? 0.5 : Math.sin(s * 0.6) * 0.12, gesto === "ouvido" ? -0.25 : 0]}>
          <Peca geo="esfera" args={[cabecaR]} cor={visual.pele} />
          <Peca geo="esfera" args={[cabecaR * 0.18]} pos={[0, -cabecaR * 0.1, cabecaR * 0.98]} cor={visual.pele} contorno={0.6} />
          {[-1, 1].map((l) => (
            <group key={l} position={[l * cabecaR * 0.38, cabecaR * 0.18, cabecaR * 0.86]}>
              <Peca geo="esfera" args={[cabecaR * 0.2]} cor="#ffffff" contorno={0.5} />
              <Peca geo="esfera" args={[cabecaR * 0.1]} pos={[0, 0, cabecaR * 0.13]} cor="#1d1612" contorno={0} />
            </group>
          ))}
          {/* sobrancelhas: franzem quando a ação pede */}
          {[-1, 1].map((l) => (
            <Peca key={"s" + l} geo="caixa" args={[cabecaR * 0.34, cabecaR * 0.07, cabecaR * 0.05]} pos={[l * cabecaR * 0.38, cabecaR * 0.48, cabecaR * 0.88]} rot={[0, 0, /franz|séria|seria/.test(acao ?? "") ? -l * 0.35 : l * 0.08]} cor="#2b2420" contorno={0} />
          ))}
          <Peca geo="caixa" args={[cabecaR * (gesto === "rir" ? 0.55 : 0.32), cabecaR * (gesto === "rir" ? 0.2 : 0.06), cabecaR * 0.05]} pos={[0, -cabecaR * 0.45, cabecaR * 0.9]} cor={gesto === "rir" ? "#7a2a22" : "#5a2b22"} contorno={0} />
          {/* cabelo sempre para trás: nunca cobre olhos e boca */}
          <Peca geo="esfera" args={[cabecaR * 1.03]} pos={[0, cabecaR * 0.12, -cabecaR * 0.18]} esc={[1, 0.95, 0.9]} cor={visual.cabelo ?? "#3a2a1f"} contorno={0} />
          {visual.acessorio === "lenco" && <Peca geo="esfera" args={[cabecaR * 1.08]} pos={[0, cabecaR * 0.32, -cabecaR * 0.12]} esc={[1, 0.7, 0.95]} cor={visual.assinatura} />}
          {visual.acessorio === "touca" && <Peca geo="cilindro" args={[cabecaR * 0.9, cabecaR * 0.95, cabecaR * 0.8]} pos={[0, cabecaR * 0.95, 0]} cor="#f6f3ea" />}
          {visual.acessorio === "chapeu" && <Peca geo="cilindro" args={[cabecaR * 1.6, cabecaR * 1.6, cabecaR * 0.12]} pos={[0, cabecaR * 0.8, 0]} cor={visual.assinatura} />}
          {visual.acessorio === "xale" && <Peca geo="esfera" args={[cabecaR * 0.42]} pos={[0, cabecaR * 0.35, -cabecaR * 0.95]} cor={visual.cabelo ?? "#cfcac4"} />}
        </group>
      </group>
    </group>
  );
};
