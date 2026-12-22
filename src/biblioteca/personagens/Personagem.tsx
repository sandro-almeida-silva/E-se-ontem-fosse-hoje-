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

type Gesto = "aplaude" | "bordar" | "digitar" | "apontar" | "esfregar" | "erguer" | "ouvido" | "pegar" | "rir" | "bracos_cruzados" | "dar" | "correr" | "celular" | "servir" | "parado";

function gestoDe(acao = ""): Gesto {
  const a = acao.toLowerCase();
  if (/aplaude|comemora|vibra/.test(a)) return "aplaude";
  if (/borda|costura|agulha|croch/.test(a)) return "bordar";
  if (/digita|toca na tela|aperta o bot|paga|pix|rola a tela|escreve/.test(a)) return "digitar";
  if (/aponta|mostra o papel|ergue o papel/.test(a)) return "apontar";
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

function objetoNaMao(acao = ""): "garrafa" | "pao" | "caixinha" | "escova" | "carne" | "lanterna" | "celular" | "papel" | "bordado" | null {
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

const Braco: React.FC<{ lado: 1 | -1; ombro: [number, number, number]; comp: number; rot: [number, number, number]; cor: string; pele: string; mao?: React.ReactNode }> = ({ ombro, comp, rot, cor, mao }) => (
  <group position={ombro} rotation={rot}>
    {/* braço de traço único, como nos eps. 1 a 8 */}
    <Peca geo="capsula" args={[comp * 0.05, comp * 0.85]} pos={[0, -comp * 0.47, 0]} cor={cor} contorno={2.5} />
    <group position={[0, -comp * 0.95, 0]}>
      <Peca geo="esfera" args={[comp * 0.085]} cor="#1d1612" contorno={0} />
      {mao && <group position={[0, -0.02, 0.03]}>{mao}</group>}
    </group>
  </group>
);

export const Personagem: React.FC<PersonagemProps> = ({ ficha, visual, acao, sentado, alturaAssento = 0.45, segundos, andando, velocidade, semente }) => {
  const H = ficha.altura;
  const R = ficha.raio;
  const gesto = gestoDe(acao);
  const crianca = ficha.tipo === "crianca";
  // Proporções dos eps. 1 a 8 (toon.ts, BUILD): cabeça 1, tronco-feijão 1,1 e pernas 1,4, em alturas de cabeça.
  // Criança: cabeça maior, pernas mais curtas.
  const B = crianca ? { torso: 0.85, legs: 1.0 } : { torso: 1.1, legs: 1.4 };
  const HH = H / (1 + B.torso + B.legs);
  const cabecaR = HH * 0.52;
  const pernaL = HH * B.legs;
  const troncoA = HH * B.torso;
  const bracoL = HH * 1.05;
  const TINTA = "#1d1612";
  const misturar = (a: string, b: string, t: number) => {
    const ca = parseInt(a.slice(1), 16), cb = parseInt(b.slice(1), 16);
    const c = [16, 8, 0].map((sh) => Math.round(((ca >> sh) & 255) * (1 - t) + ((cb >> sh) & 255) * t));
    return "#" + c.map((x) => x.toString(16).padStart(2, "0")).join("");
  };
  const corPerna = misturar(visual.calca ?? "#3c4a63", TINTA, 0.55);
  const corBraco = misturar(visual.roupa, TINTA, 0.5);
  const s = segundos + semente * 0.73;

  // ciclo de passada pela distância andada: o pé nunca "patina" no chão
  const fase = (andando / (pernaL * 1.25)) * Math.PI;
  const passo = velocidade > 0.05 ? Math.sin(fase) * Math.min(0.7, 0.3 + velocidade * 0.25) : 0;
  const quique = velocidade > 0.05 ? Math.abs(Math.sin(fase)) * 0.03 : 0;
  const respira = 1 + Math.sin(s * 2.2) * 0.012;
  const act = (acao ?? "").toLowerCase();
  const susto = /susto|tremendo|assusta|pálid|palid|espanta/.test(act);
  const braba = /desconfia|séria|seria|franz|vigia|segura a mão|segura a mao|cruza/.test(act);
  const falando = /fala|zomba|pergunta|diz|grita|pede|responde|mostra a tela|lê em voz/.test(act) && gesto !== "rir";
  const piscando = Math.sin(s * 1.7 + semente) > 0.985 || (s % 3.1) < 0.12;
  const riso = gesto === "rir" ? Math.sin(s * 18) * 0.04 : 0;

  const quadrilY = sentado ? alturaAssento + 0.05 : pernaL + quique;
  const ombroY = troncoA * 0.86;

  // braços: rotação [x (frente/trás), y, z (abrir)]
  let bE: [number, number, number] = [-passo * 0.8 + Math.sin(s * 1.3) * 0.04, 0, 0.12];
  let bD: [number, number, number] = [passo * 0.8 + Math.sin(s * 1.1 + 1) * 0.04, 0, -0.12];
  if (gesto === "aplaude") { const ap = Math.abs(Math.sin(s * 8)); bE = [-1.3, -0.15 + ap * 0.5, 0.2 + ap * 0.2]; bD = [-1.3, 0.15 - ap * 0.5, -0.2 - ap * 0.2]; }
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

  const item = objetoNaMao(acao);
  const mao =
    item === "garrafa" ? (
      <group position={[0, -0.12, 0]}>
        <Peca geo="cilindro" args={[0.04, 0.045, 0.2]} cor={PALETA.vidro} contorno={0.6} />
        <Peca geo="cilindro" args={[0.02, 0.035, 0.08]} pos={[0, 0.13, 0]} cor={PALETA.vidro} contorno={0.6} />
      </group>
    ) : item === "celular" ? (
      <group position={[0, -0.04, 0.05]} rotation={[-0.6, 0, 0]}>
        <Peca geo="caixa" args={[0.075, 0.15, 0.012]} cor="#22262c" contorno={0.8} />
        <Peca geo="caixa" args={[0.062, 0.128, 0.004]} pos={[0, 0, 0.008]} cor="#bfe6ff" emissivo="#7cc7ff" contorno={0} plano />
      </group>
    ) : item === "papel" ? (
      <Peca geo="caixa" args={[0.13, 0.17, 0.006]} pos={[0, -0.05, 0.05]} rot={[-0.4, 0, 0.1]} cor="#fbf6e6" contorno={0.7} />
    ) : item === "bordado" ? (
      <group position={[0, -0.05, 0.06]} rotation={[-0.5, 0, 0]}>
        <Peca geo="cilindro" args={[0.09, 0.09, 0.02]} rot={[Math.PI / 2, 0, 0]} cor="#e9d6a8" contorno={0.7} />
        <Peca geo="cilindro" args={[0.075, 0.075, 0.024]} rot={[Math.PI / 2, 0, 0]} cor="#f6f0e0" contorno={0} />
        <Peca geo="esfera" args={[0.022]} pos={[0.02, 0.01, 0.02]} cor="#d33a4a" contorno={0} />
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
      {/* pernas finas de traço único, com bota pequena */}
      {[-1, 1].map((lado) => (
        <group key={lado} position={[lado * R * 0.32, quadrilY + 0.02, 0]} rotation={pernaRot(lado as 1 | -1)}>
          <Peca geo="capsula" args={[pernaL * 0.045, pernaL * 0.9]} pos={[0, -pernaL * 0.5, 0]} cor={corPerna} contorno={2.5} />
          <Peca geo="esfera" args={[pernaL * 0.075]} pos={[0, -pernaL * 0.98, pernaL * 0.05]} esc={[1, 0.6, 1.5]} cor="#2b2420" />
        </group>
      ))}
      {sentado &&
        [-1, 1].map((lado) => (
          <Peca key={"c" + lado} geo="capsula" args={[pernaL * 0.045, alturaAssento * 0.75]} pos={[lado * R * 0.32, alturaAssento * 0.5, pernaL * 0.85]} cor={corPerna} contorno={2.5} />
        ))}
      {/* tronco-feijão: mais largo embaixo, sem pescoço */}
      <group position={[0, quadrilY, 0]} rotation={[gesto === "correr" ? 0.25 : riso * 2, 0, 0]} scale={[respira, respira, respira]}>
        <Peca geo="esfera" args={[1]} pos={[0, troncoA * 0.42, 0]} esc={[R * 0.95, troncoA * 0.56, R * 0.8]} cor={visual.roupa} contorno={1.2} />
        <Peca geo="esfera" args={[1]} pos={[0, troncoA * 0.78, 0]} esc={[R * 0.72, troncoA * 0.32, R * 0.62]} cor={visual.roupa} contorno={1.2} />
        {visual.acessorio === "xale" && <Peca geo="esfera" args={[1]} pos={[0, troncoA * 0.84, 0]} esc={[R * 0.82, troncoA * 0.2, R * 0.7]} cor={visual.assinatura} contorno={1.2} />}
        {visual.acessorio === "fone" && (
          <group position={[0, troncoA * 0.98, 0]}>
            <Peca geo="cilindro" args={[R * 0.5, R * 0.5, 0.03]} cor="#2f343a" contorno={1} />
            {[-1, 1].map((l) => <Peca key={l} geo="esfera" args={[R * 0.14]} pos={[l * R * 0.5, 0, R * 0.05]} esc={[0.6, 1, 1]} cor={visual.assinatura} />)}
          </group>
        )}
        {/* botões ou faixa da cor de assinatura, pequenos, como nos uniformes dos eps. anteriores */}
        {visual.acessorio !== "xale" && [0.35, 0.55].map((f) => (
          <Peca key={f} geo="esfera" args={[R * 0.06]} pos={[0, troncoA * f, R * 0.79]} cor={visual.assinatura === visual.roupa ? "#ffffff" : visual.assinatura} contorno={0.8} />
        ))}
        <Braco lado={-1} ombro={[-R * 0.68, ombroY, 0]} comp={bracoL} rot={bE} cor={corBraco} pele={visual.pele} />
        <Braco lado={1} ombro={[R * 0.68, ombroY, 0]} comp={bracoL} rot={bD} cor={corBraco} pele={visual.pele} mao={mao} />
        {/* cabeça redonda grande */}
        <group position={[0, troncoA + cabecaR * 0.86, 0]} rotation={[gesto === "ouvido" ? 0 : Math.sin(s * 0.9) * 0.05, gesto === "ouvido" ? 0.5 : Math.sin(s * 0.6) * 0.12, gesto === "ouvido" ? -0.25 : 0]}>
          {/* cabeça do Ricks Clips: clara, mais larga que alta, sem nariz, contorno grosso de pincel, sem luz de cena */}
          <Peca geo="esfera" args={[cabecaR]} esc={[1.1, 0.98, 0.96]} cor={visual.pele} contorno={2.6} plano />
          {/* sobrancelhas grossas e arqueadas, sempre visíveis e altas na testa */}
          {[-1, 1].map((l) => (
            <Peca key={"s" + l} geo="capsula" args={[cabecaR * 0.045, cabecaR * 0.3]} pos={[l * cabecaR * 0.4, cabecaR * (0.5 + (susto ? 0.12 : 0)), cabecaR * 0.86]} rot={[0, 0, Math.PI / 2 + (braba ? -l * 0.4 : susto ? l * 0.25 : l * 0.12)]} cor={TINTA} contorno={0} plano />
          ))}
          {/* olhos: ovais altos; anel branco no susto; traço no riso; meia pálpebra na cara fechada */}
          {[-1, 1].map((l) =>
            gesto === "rir" ? (
              <group key={l} position={[l * cabecaR * 0.34, cabecaR * 0.17, cabecaR * 0.92]}>
                <Peca geo="caixa" args={[cabecaR * 0.2, cabecaR * 0.05, cabecaR * 0.04]} rot={[0, 0, -l * 0.6]} pos={[0, cabecaR * 0.05, 0]} cor={TINTA} contorno={0} plano />
                <Peca geo="caixa" args={[cabecaR * 0.2, cabecaR * 0.05, cabecaR * 0.04]} rot={[0, 0, l * 0.6]} pos={[0, -cabecaR * 0.05, 0]} cor={TINTA} contorno={0} plano />
              </group>
            ) : susto ? (
              <group key={l} position={[l * cabecaR * 0.34, cabecaR * 0.17, cabecaR * 0.9]}>
                <Peca geo="esfera" args={[cabecaR * 0.17]} esc={[1, 1.1, 0.4]} cor="#ffffff" contorno={0.9} plano />
                <Peca geo="esfera" args={[cabecaR * 0.06]} pos={[0, 0, cabecaR * 0.07]} esc={[1, 1, 0.5]} cor={TINTA} contorno={0} plano />
              </group>
            ) : (
              <Peca key={l} geo="esfera" args={[cabecaR * 0.1]} pos={[l * cabecaR * 0.34, cabecaR * 0.16, cabecaR * 0.92]} esc={[0.9, (piscando ? 0.18 : 1.7), 0.5]} cor={TINTA} contorno={0} plano />
            ),
          )}
          {/* boca: sorriso em D com fileira de dentes quando ri, fala ou sorri; traço pesado quando brava */}
          {gesto === "rir" || falando ? (
            <group position={[0, -cabecaR * 0.36, cabecaR * 0.88]} scale={[1, falando ? 0.5 + Math.abs(Math.sin(s * 11)) * 0.75 : 1, 1]}>
              <Peca geo="esfera" args={[cabecaR * 0.26]} esc={[1.25, 0.8, 0.4]} cor="#3a1512" contorno={0.5} plano />
              <Peca geo="caixa" args={[cabecaR * 0.42, cabecaR * 0.07, cabecaR * 0.03]} pos={[0, cabecaR * 0.1, cabecaR * 0.07]} cor="#ffffff" contorno={0} plano />
            </group>
          ) : braba ? (
            <Peca geo="capsula" args={[cabecaR * 0.045, cabecaR * 0.3]} rot={[0, 0, Math.PI / 2 - 0.12]} pos={[0, -cabecaR * 0.4, cabecaR * 0.9]} cor={TINTA} contorno={0} plano />
          ) : (
            <Peca geo="capsula" args={[cabecaR * 0.04, cabecaR * 0.24]} rot={[0, 0, Math.PI / 2]} pos={[0, -cabecaR * 0.36, cabecaR * 0.9]} cor={TINTA} contorno={0} plano />
          )}
          {/* cabelo só no alto e atrás: nunca cobre olhos e boca */}
          <Peca geo="esfera" args={[cabecaR * 1.02]} pos={[0, cabecaR * 0.2, -cabecaR * 0.14]} esc={[1, 0.88, 0.92]} cor={visual.cabelo ?? "#3a2a1f"} contorno={0} />
          {visual.acessorio === "lenco" && <Peca geo="esfera" args={[cabecaR * 1.06]} pos={[0, cabecaR * 0.36, -cabecaR * 0.1]} esc={[1, 0.62, 0.95]} cor={visual.assinatura} />}
          {visual.acessorio === "touca" && <Peca geo="cilindro" args={[cabecaR * 0.9, cabecaR * 0.95, cabecaR * 0.8]} pos={[0, cabecaR * 1.0, 0]} cor="#f6f3ea" />}
          {visual.acessorio === "chapeu" && <Peca geo="cilindro" args={[cabecaR * 1.5, cabecaR * 1.5, cabecaR * 0.1]} pos={[0, cabecaR * 0.82, 0]} cor={visual.assinatura} />}
          {visual.acessorio === "bone" && (
            <group position={[0, cabecaR * 0.74, -cabecaR * 0.06]}>
              <Peca geo="esfera" args={[cabecaR * 0.9]} esc={[1, 0.45, 1]} cor={visual.assinatura} />
              <Peca geo="cilindro" args={[cabecaR * 0.5, cabecaR * 0.5, cabecaR * 0.05]} pos={[0, -cabecaR * 0.04, cabecaR * 0.62]} esc={[1, 1, 0.7]} cor={visual.assinatura} />
            </group>
          )}
          {visual.acessorio === "xale" && <Peca geo="esfera" args={[cabecaR * 0.38]} pos={[0, cabecaR * 0.45, -cabecaR * 0.9]} cor={visual.cabelo ?? "#cfcac4"} />}
        </group>
      </group>
    </group>
  );
};
