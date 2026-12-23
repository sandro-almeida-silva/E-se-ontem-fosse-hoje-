// Personagem cartoon com contorno de tinta. Proporções vêm da ficha da planta (altura e raio);
// cores e acessório vêm do episodio.json. A ação narrada vira animação pelo verbo do campo "acao".
import React, { useMemo } from "react";
import * as THREE from "three";
import type { FichaPersonagem, Visual } from "../../nucleo/planta";
import { Peca, PALETA } from "../estilo";
import { ROSTOS, expressaoDe, type Expressao } from "./rosto";
import { gestoDe, objetoNaMao, bracosDe, cotoveloDe, medidasDe, tempoDe } from "./poses";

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
  tela?: string; // texto mostrado na tela do celular
  acaoAnt?: string; // ação anterior (para a transição suave)
  mistura?: number; // 0 a 1: quanto da transição já passou
  carrega?: React.ReactNode; // objeto da cena que está na mão direita
  expressao?: string; // ver rosto.ts e docs/regras-de-cena.md
  olharX?: number; // -1 a 1: para onde os olhos olham (no espaço da cabeça)
  olharY?: number;
}

function texturaTela(texto: string) {
  const c = document.createElement("canvas");
  c.width = 256; c.height = 512;
  const g = c.getContext("2d")!;
  const pix = texto.startsWith("PIX|");
  const bloqueado = texto.startsWith("BLOQ|");
  const corpo = texto.replace(/^(PIX|BLOQ)\|/, "");
  g.fillStyle = bloqueado ? "#2a2d34" : "#f2f5f9"; g.fillRect(0, 0, 256, 512);
  g.fillStyle = bloqueado ? "#b3261e" : pix ? "#1a8f6a" : "#25a06b"; g.fillRect(0, 0, 256, 70);
  g.fillStyle = "#ffffff"; g.font = "bold 30px Inter, sans-serif"; g.fillText(pix ? "Pix" : bloqueado ? "Bloqueado" : "Mensagens", 16, 46);
  g.font = "bold 28px Inter, sans-serif";
  const palavras = corpo.split(" "); const linhas: string[] = []; let l = "";
  for (const w of palavras) { if (g.measureText(l + w).width > 190) { linhas.push(l.trim()); l = ""; } l += w + " "; }
  linhas.push(l.trim());
  const alt = linhas.length * 34 + 30;
  g.fillStyle = bloqueado ? "#5a1d1a" : "#ffffff"; g.strokeStyle = "#c9d2dc"; g.lineWidth = 3;
  g.beginPath(); g.roundRect(14, 100, 228, alt, 18); g.fill(); g.stroke();
  g.fillStyle = bloqueado ? "#ffd7d4" : "#1d1612";
  linhas.forEach((t, i) => g.fillText(t, 26, 138 + i * 34));
  if (pix) { g.fillStyle = "#1a8f6a"; g.beginPath(); g.roundRect(24, 380, 208, 70, 18); g.fill(); g.fillStyle = "#fff"; g.font = "bold 30px Inter, sans-serif"; g.fillText("CONFIRMAR", 44, 425); }
  const t = new THREE.CanvasTexture(c); t.colorSpace = THREE.SRGBColorSpace; return t;
}

const Braco: React.FC<{ lado: 1 | -1; ombro: [number, number, number]; comp: number; rot: [number, number, number]; dobra: number; cor: string; pele: string; mao?: React.ReactNode }> = ({ ombro, comp, rot, dobra, cor, mao }) => (
  <group position={ombro} rotation={[rot[0], rot[1], -rot[2]]}>
    {/* braço de traço com cotovelo: o antebraço dobra para a frente */}
    <Peca geo="capsula" args={[comp * 0.05, comp * 0.4]} pos={[0, -comp * 0.25, 0]} cor={cor} contorno={2.5} />
    <Peca geo="esfera" args={[comp * 0.056]} pos={[0, -comp * 0.5, 0]} cor={cor} contorno={1.5} />
    <group position={[0, -comp * 0.5, 0]} rotation={[-dobra, 0, 0]}>
      <Peca geo="capsula" args={[comp * 0.045, comp * 0.36]} pos={[0, -comp * 0.23, 0]} cor={cor} contorno={2.5} />
      <group position={[0, -comp * 0.45, 0]}>
        <Peca geo="esfera" args={[comp * 0.085]} cor="#1d1612" contorno={0} />
        {mao && <group position={[0, -0.02, 0.03]}>{mao}</group>}
      </group>
    </group>
  </group>
);

const suave = (x: number) => x * x * (3 - 2 * x);
// transição com antecipação e leve passada do ponto (a pose "estala" um pouco antes de assentar)
const sobe = (x: number) => { const t = Math.min(1, Math.max(0, x)); const c1 = 1.5; return 1 + (c1 + 1) * Math.pow(t - 1, 3) + c1 * Math.pow(t - 1, 2); };
const lerp3 = (a: number[], b: number[], t: number): [number, number, number] => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];

export const Personagem: React.FC<PersonagemProps> = ({ ficha, visual, acao, sentado, alturaAssento = 0.45, segundos, andando, velocidade, semente, tela, acaoAnt, mistura = 1, carrega, expressao, olharX = 0, olharY = 0 }) => {
  const H = ficha.altura;
  const R = ficha.raio;
  const gesto0 = gestoDe(acao);
  const gesto = carrega && (gesto0 === "parado" || gesto0 === "pegar") ? "carregar" : gesto0;
  const gestoAnt = gestoDe(acaoAnt);
  const forma = visual.forma ?? {};
  const m = medidasDe(ficha, forma);
  const { HH, cabecaR, pernaL, troncoA, bracoL } = m;
  const ritmo = forma.ritmo ?? "firme";
  const amp = (ritmo === "nervoso" ? 1.5 : ritmo === "lento" ? 0.8 : ritmo === "mole" ? 1.2 : 1) * 1.6;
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
  const quique = velocidade > 0.05 ? Math.abs(Math.sin(fase)) * 0.03 : (ritmo === "saltitante" && !sentado ? Math.abs(Math.sin(s * 3.3)) * 0.022 : 0);
  // pisada no lugar: a cada ~2,6 s um pé sai do chão e volta (ninguém fica plantado)
  const tp = (s * 0.95 + semente * 0.37) / 2.6, kp = Math.floor(tp), fp = tp - kp;
  const pisa = velocidade <= 0.05 && !sentado && fp < 0.28 ? Math.sin((fp / 0.28) * Math.PI) : 0;
  const peDaPisada = kp % 2 === 0 ? 1 : -1;
  const respira = 1 + Math.sin(s * 2.2) * 0.012 * (ritmo === "lento" ? 1.6 : 1);
  const act = (acao ?? "").toLowerCase();
  const expr: Expressao = (expressao as Expressao) ?? expressaoDe(acao, gesto);
  const rosto = ROSTOS[expr] ?? ROSTOS.simpatica;
  const susto = expr === "apavorada" || expr === "surpresa" || expr === "travada";
  const braba = expr === "brava";
  const falando = /fala|zomba|pergunta|diz|grita|pede|responde|mostra a tela|lê em voz/.test(act) && gesto !== "rir";
  const piscando = Math.sin(s * 1.7 + semente) > 0.985 || (s % 3.1) < 0.12;
  const riso = gesto === "rir" ? Math.sin(s * 18) * 0.04 : 0;

  const quadrilY = sentado ? alturaAssento + 0.05 : pernaL + quique + pisa * 0.025 + (falando ? Math.abs(Math.sin(s * 5.2)) * 0.012 : 0);
  const ombroY = troncoA * 0.86;
  const ombroX = m.ombroX;
  const [cintBaixo, cintAlto] = m.cintura;

  // braços: rotação [x (frente/trás), y, z (abrir)]
  const mix = sobe(mistura);
  let [bE, bD] = bracosDe(gesto, s, passo, riso, ritmo, m.abre);
  let [cE, cD] = cotoveloDe(gesto, s, ritmo);
  if (mistura < 1 && acaoAnt !== undefined) {
    const [aE, aD] = bracosDe(gestoAnt, s, passo, riso, ritmo, m.abre);
    const [dE, dD] = cotoveloDe(gestoAnt, s, ritmo);
    bE = lerp3(aE, bE, mix); bD = lerp3(aD, bD, mix);
    cE = dE + (cE - dE) * mix; cD = dD + (cD - dD) * mix;
  }
  // movimento secundário: peso que passa de um pé para o outro, torção do tronco e cabeça que atrasa em relação ao corpo
  const ts = tempoDe(s, ritmo);
  const parado = velocidade < 0.05;
  const balanco = parado ? Math.sin(ts * 0.62 + semente) * 0.022 * amp - pisa * peDaPisada * 0.02 : 0;
  // olhar que muda de direção de vez em quando (segura e vira rápido, como gente)
  const alvoOlhar = (k: number) => Math.sin(k * 91.7 + semente * 3.1) * 0.38;
  const tk = ts / 1.7 + semente * 0.21, kk = Math.floor(tk), fk = tk - kk;
  const olhar = alvoOlhar(kk - 1) + (alvoOlhar(kk) - alvoOlhar(kk - 1)) * suave(Math.min(1, fk / 0.22));
  const rolagem = -balanco * 1.8 + (parado ? Math.sin(ts * 1.1) * 0.015 * amp : 0);
  const torcao = Math.sin(ts * 0.8 + 0.5) * 0.07 * amp + (gesto === "gesticula" || gesto === "apontar" ? Math.sin(ts * 2.6) * 0.1 : 0);
  const curvado = (forma.curvado ?? 0) + (ritmo === "mole" ? 0.05 : 0) + (gesto === "bordar" || gesto === "digitar" || gesto === "celular" ? 0.12 : 0) + (gesto === "correr" ? 0.25 : 0);
  const cabX = Math.sin(ts * 0.9 - 0.7) * 0.05 * amp - curvado * 0.7 + (falando ? Math.sin(s * 7.5) * 0.05 : 0) + (susto ? -0.12 : 0);
  const cabY = Math.sin(ts * 0.6 - 0.9) * 0.06 * amp - torcao * 0.6 + olhar;
  const cabZ = Math.sin(ts * 0.7 - 0.4) * 0.05 * amp + (braba ? 0.04 : 0);
  const texTela = useMemo(() => (tela ? texturaTela(tela) : null), [tela]);

  const item = objetoNaMao(acao);
  const mao = carrega ? carrega :
    item === "garrafa" ? (
      <group position={[0, -0.12, 0]}>
        <Peca geo="cilindro" args={[0.04, 0.045, 0.2]} cor={PALETA.vidro} contorno={0.6} />
        <Peca geo="cilindro" args={[0.02, 0.035, 0.08]} pos={[0, 0.13, 0]} cor={PALETA.vidro} contorno={0.6} />
      </group>
    ) : item === "celular" ? (
      <group position={[0, -0.04, 0.05]} rotation={[-0.6, 0, 0]}>
        <Peca geo="caixa" args={[0.075, 0.15, 0.012]} cor="#22262c" contorno={0.8} />
        {texTela ? (
          <mesh position={[0, 0, 0.0085]}>
            <planeGeometry args={[0.064, 0.13]} />
            <meshBasicMaterial map={texTela} toneMapped={false} />
          </mesh>
        ) : (
          <Peca geo="caixa" args={[0.062, 0.128, 0.004]} pos={[0, 0, 0.008]} cor="#bfe6ff" emissivo="#7cc7ff" contorno={0} plano />
        )}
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

  const sob = forma.sobrancelha ?? "grossa";
  const sobE = sob === "fina" ? 0.024 : 0.045, sobL = sob === "fina" ? 0.26 : 0.3, sobArq = sob === "arqueada" ? 0.3 : 0;
  const ol = forma.olhos ?? "oval";
  const olR = ol === "grande" ? 0.14 : ol === "pequeno" ? 0.068 : 0.1;
  const olEy = ol === "grande" ? 1.5 : ol === "semi" ? 0.95 : ol === "pequeno" ? 1.25 : 1.7;
  const olEx = ol === "semi" ? 1.2 : 0.9;
  const extras = forma.extras ?? [];
  const estiloCabelo = forma.cabelo ?? "curto";
  const corCabelo = visual.cabelo ?? "#3a2a1f";
  const corSombra = misturar(visual.pele, TINTA, 0.3);

  const pernaRot = (lado: 1 | -1): [number, number, number] => (sentado ? [-Math.PI / 2, 0, 0] : [lado * passo - (lado === peDaPisada ? pisa * 0.35 : 0), 0, 0]);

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
      <group position={[balanco, quadrilY, 0]} rotation={[curvado + riso * 2, torcao, rolagem]} scale={[respira, respira, respira]}>
        <Peca geo="esfera" args={[1]} pos={[0, troncoA * 0.42, 0]} esc={[R * cintBaixo, troncoA * 0.56, R * 0.8]} cor={visual.roupa} contorno={1.2} />
        <Peca geo="esfera" args={[1]} pos={[0, troncoA * 0.78, 0]} esc={[R * cintAlto, troncoA * 0.32, R * 0.62]} cor={visual.roupa} contorno={1.2} />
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
        <Braco lado={-1} ombro={[-ombroX, ombroY, 0]} comp={bracoL} rot={bE} dobra={cE} cor={corBraco} pele={visual.pele} />
        <Braco lado={1} ombro={[ombroX, ombroY, 0]} comp={bracoL} rot={bD} dobra={cD} cor={corBraco} pele={visual.pele} mao={mao} />
        {/* cabeça redonda grande */}
        <group position={[0, troncoA + cabecaR * 0.86, 0]} rotation={gesto === "ouvido" ? [0, 0.5, -0.25] : [cabX, cabY, cabZ]}>
          {/* cabeça do Ricks Clips: clara, mais larga que alta, sem nariz, contorno grosso de pincel, sem luz de cena */}
          <Peca geo="esfera" args={[cabecaR]} esc={[1.1, 0.98, 0.96]} cor={visual.pele} contorno={2.6} plano />
          {/* sobrancelhas: altura e inclinação vêm da expressão (inclinação do lado de dentro; + preocupado, - bravo) */}
          {[-1, 1].map((l, k) => (
            <Peca key={"s" + l} geo="capsula" args={[cabecaR * sobE, cabecaR * sobL]} pos={[l * cabecaR * 0.4, cabecaR * (0.5 + rosto.sobAltura[k] + Math.sin(s * 1.9 + l) * 0.02 + (falando ? Math.max(0, Math.sin(s * 6 + l * 2)) * 0.04 : 0)), cabecaR * 0.86]} rot={[0, 0, Math.PI / 2 - l * (rosto.sobDentro[k] + sobArq * 0.5)]} cor={TINTA} contorno={0} plano />
          ))}
          {/* olhos: ovais altos que seguem o olhar; anel branco no espanto; "> <" na gargalhada; pálpebra conforme a expressão */}
          {[-1, 1].map((l) =>
            rosto.olhoRiso ? (
              <group key={l} position={[l * cabecaR * 0.34, cabecaR * 0.17, cabecaR * 0.92]}>
                <Peca geo="caixa" args={[cabecaR * 0.2, cabecaR * 0.05, cabecaR * 0.04]} rot={[0, 0, -l * 0.6]} pos={[0, cabecaR * 0.05, 0]} cor={TINTA} contorno={0} plano />
                <Peca geo="caixa" args={[cabecaR * 0.2, cabecaR * 0.05, cabecaR * 0.04]} rot={[0, 0, l * 0.6]} pos={[0, -cabecaR * 0.05, 0]} cor={TINTA} contorno={0} plano />
              </group>
            ) : rosto.olhoBranco ? (
              <group key={l} position={[l * cabecaR * 0.34, cabecaR * 0.17, cabecaR * 0.9]}>
                <Peca geo="esfera" args={[cabecaR * 0.17]} esc={[1, 1.1, 0.4]} cor="#ffffff" contorno={0.9} plano />
                <Peca geo="esfera" args={[cabecaR * 0.06]} pos={[olharX * cabecaR * 0.07 + Math.sin(s * 23) * cabecaR * 0.006, olharY * cabecaR * 0.07, cabecaR * 0.07]} esc={[1, 1, 0.5]} cor={TINTA} contorno={0} plano />
              </group>
            ) : (
              <Peca key={l} geo="esfera" args={[cabecaR * olR]} pos={[l * cabecaR * 0.34 + olharX * cabecaR * 0.07 + Math.sin(s * 0.9 + semente) * cabecaR * 0.025, cabecaR * (0.16 + olharY * 0.05), cabecaR * 0.92]} esc={[olEx, piscando ? 0.18 : olEy * Math.min(1.25, rosto.olhoAbertura), 0.5]} cor={TINTA} contorno={0} plano />
            ),
          )}
          {rosto.bochecha > 0 && !extras.includes("bochechas") && [-1, 1].map((l) => <Peca key={"rb" + l} geo="esfera" args={[cabecaR * 0.15]} pos={[l * cabecaR * 0.62, -cabecaR * 0.14, cabecaR * 0.78]} esc={[1.2, 0.8, 0.3]} cor={misturar(visual.pele, "#f07a7a", 0.35 + rosto.bochecha * 0.45)} contorno={0} plano />)}
          {rosto.suor && <Peca geo="esfera" args={[cabecaR * 0.09]} pos={[cabecaR * 0.78, cabecaR * (0.45 - ((s * 0.6) % 1) * 0.35), cabecaR * 0.62]} esc={[0.7, 1.15, 0.5]} cor="#8fd3ff" contorno={0.6} plano />}
          {/* boca: falando abre e fecha; fora da fala segue a expressão */}
          {falando || rosto.boca === "aberta" ? (
            <group position={[0, -cabecaR * 0.36, cabecaR * 0.88]} scale={[1, falando ? 0.45 + Math.abs(Math.sin(s * 11)) * 0.7 : 1, 1]}>
              <Peca geo="esfera" args={[cabecaR * 0.26]} esc={[1.25, 0.8, 0.4]} cor="#3a1512" contorno={0.5} plano />
              <Peca geo="esfera" args={[cabecaR * 0.26]} pos={[0, cabecaR * 0.12, cabecaR * 0.05]} esc={[0.92, 0.3, 0.42]} cor="#fbf7ef" contorno={0} plano />
              <Peca geo="esfera" args={[cabecaR * 0.26]} pos={[0, -cabecaR * 0.11, cabecaR * 0.05]} esc={[0.7, 0.32, 0.42]} cor="#e0646a" contorno={0} plano />
            </group>
          ) : rosto.boca === "sorrisao" ? (
            <group position={[0, -cabecaR * 0.32, cabecaR * 0.89]}>
              <Peca geo="esfera" args={[cabecaR * 0.24]} esc={[1.25, 0.55, 0.35]} pos={[0, -cabecaR * 0.06, 0]} cor="#3a1512" contorno={0.5} plano />
              <Peca geo="esfera" args={[cabecaR * 0.24]} pos={[0, 0, cabecaR * 0.04]} esc={[1.3, 0.3, 0.4]} cor={visual.pele} contorno={0} plano />
            </group>
          ) : rosto.boca === "o" ? (
            <Peca geo="esfera" args={[cabecaR * 0.1]} pos={[0, -cabecaR * 0.38, cabecaR * 0.9]} esc={[0.9, 1.2 + Math.sin(s * 3) * 0.1, 0.4]} cor="#3a1512" contorno={0.5} plano />
          ) : rosto.boca === "reta" ? (
            <Peca geo="capsula" args={[cabecaR * 0.04, cabecaR * 0.24]} rot={[0, 0, Math.PI / 2]} pos={[0, -cabecaR * 0.38, cabecaR * 0.9]} cor={TINTA} contorno={0} plano />
          ) : rosto.boca === "tremida" ? (
            <group position={[0, -cabecaR * 0.38, cabecaR * 0.9]}>
              {[-1.5, -0.5, 0.5, 1.5].map((k) => <Peca key={k} geo="capsula" args={[cabecaR * 0.032, cabecaR * 0.08]} rot={[0, 0, Math.PI / 2 + (k % 2 === 0 ? 0 : 0) + (Math.round(k + 1.5) % 2 ? 0.5 : -0.5)]} pos={[k * cabecaR * 0.075, Math.sin(s * 30 + k) * cabecaR * 0.008, 0]} cor={TINTA} contorno={0} plano />)}
            </group>
          ) : rosto.boca === "lado" ? (
            <Peca geo="toro" args={[cabecaR * 0.16, cabecaR * 0.032, Math.PI * 0.55]} rot={[0, 0, Math.PI * 1.25]} pos={[cabecaR * 0.06, -cabecaR * 0.3, cabecaR * 0.9]} cor={TINTA} contorno={0} plano />
          ) : rosto.boca === "triste" ? (
            <Peca geo="toro" args={[cabecaR * 0.15, cabecaR * 0.032, Math.PI * 0.8]} rot={[0, 0, Math.PI * 0.1]} pos={[0, -cabecaR * 0.48, cabecaR * 0.88]} cor={TINTA} contorno={0} plano />
          ) : (
            <Peca geo="toro" args={[cabecaR * 0.17, cabecaR * 0.034, Math.PI * 0.8]} rot={[0, 0, Math.PI * 1.1]} pos={[0, -cabecaR * 0.24, cabecaR * 0.9]} cor={TINTA} contorno={0} plano />
          )}
          {/* cabelo só no alto e atrás: nunca cobre olhos e boca */}
          {estiloCabelo !== "calvo" && estiloCabelo !== "cacho" && <Peca geo="esfera" args={[cabecaR * 1.02]} pos={[0, cabecaR * 0.2, -cabecaR * 0.14]} esc={[1, 0.88, 0.92]} cor={corCabelo} contorno={0} />}
          {estiloCabelo === "coque" && <Peca geo="esfera" args={[cabecaR * 0.34]} pos={[0, cabecaR * 1.0, -cabecaR * 0.42]} cor={corCabelo} contorno={1.2} />}
          {estiloCabelo === "topete" && <Peca geo="capsula" args={[cabecaR * 0.2, cabecaR * 0.55]} pos={[0, cabecaR * 1.08, cabecaR * 0.12]} rot={[-0.9, 0, 0.25]} cor={corCabelo} contorno={1.2} />}
          {estiloCabelo === "franja" && <Peca geo="capsula" args={[cabecaR * 0.11, cabecaR * 0.95]} pos={[0, cabecaR * 0.8, cabecaR * 0.62]} rot={[0, 0, Math.PI / 2]} cor={corCabelo} contorno={0.8} />}
          {estiloCabelo === "trancas" && [-1, 1].map((l) => (
            <group key={"t" + l}>
              <Peca geo="capsula" args={[cabecaR * 0.15, cabecaR * 0.85]} pos={[l * cabecaR * 1.02, -cabecaR * 0.35, -cabecaR * 0.1]} rot={[0, 0, l * 0.12]} cor={corCabelo} contorno={1.2} />
              <Peca geo="esfera" args={[cabecaR * 0.17]} pos={[l * cabecaR * 1.0, cabecaR * 0.12, -cabecaR * 0.08]} cor={visual.assinatura} contorno={1} />
            </group>
          ))}
          {estiloCabelo === "cacho" && (
            <group>
              <Peca geo="esfera" args={[cabecaR * 1.08]} pos={[0, cabecaR * 0.62, -cabecaR * 0.5]} esc={[1.1, 1, 0.9]} cor={corCabelo} contorno={1.4} />
              {[-1, 1].map((l) => <Peca key={"p" + l} geo="esfera" args={[cabecaR * 0.42]} pos={[l * cabecaR * 1.05, cabecaR * 0.5, -cabecaR * 0.15]} cor={corCabelo} contorno={1.2} />)}
            </group>
          )}
          {extras.includes("oculos") && (
            <group position={[0, cabecaR * 0.16, cabecaR * 0.93]}>
              {[-1, 1].map((l) => <Peca key={"o" + l} geo="toro" args={[cabecaR * 0.2, cabecaR * 0.028]} pos={[l * cabecaR * 0.34, 0, 0]} cor={TINTA} contorno={0} plano />)}
              <Peca geo="capsula" args={[cabecaR * 0.02, cabecaR * 0.16]} rot={[0, 0, Math.PI / 2]} cor={TINTA} contorno={0} plano />
            </group>
          )}
          {extras.includes("bigode") && <Peca geo="capsula" args={[cabecaR * 0.07, cabecaR * 0.4]} pos={[0, -cabecaR * 0.2, cabecaR * 0.92]} rot={[0, 0, Math.PI / 2]} cor={corCabelo} contorno={0} plano />}
          {extras.includes("barba") && <Peca geo="esfera" args={[cabecaR * 0.58]} pos={[0, -cabecaR * 0.5, cabecaR * 0.42]} esc={[1.35, 0.6, 0.75]} cor={corSombra} contorno={0} plano />}
          {extras.includes("sardas") && [[-1, 0.5], [-1, 0.7], [-1, 0.6], [1, 0.5], [1, 0.7], [1, 0.6]].map(([l, x], i) => (
            <Peca key={"sd" + i} geo="esfera" args={[cabecaR * 0.028]} pos={[l * cabecaR * x * 0.85, -cabecaR * (0.02 + (i % 3) * 0.08), cabecaR * 0.84]} cor={misturar(visual.pele, "#a8643a", 0.75)} contorno={0} plano />
          ))}
          {extras.includes("bochechas") && [-1, 1].map((l) => <Peca key={"b" + l} geo="esfera" args={[cabecaR * 0.16]} pos={[l * cabecaR * 0.62, -cabecaR * 0.14, cabecaR * 0.78]} esc={[1.2, 0.8, 0.3]} cor="#f0a39a" contorno={0} plano />)}
          {extras.includes("rugas") && [-1, 1].map((l) => [0, 1].map((k) => <Peca key={"r" + l + k} geo="capsula" args={[cabecaR * 0.012, cabecaR * 0.12]} pos={[l * cabecaR * 0.62, cabecaR * (0.16 - k * 0.08), cabecaR * 0.78]} rot={[0, l * 0.5, Math.PI / 2 + l * (0.3 - k * 0.5)]} cor={misturar(visual.pele, TINTA, 0.5)} contorno={0} plano />))}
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
