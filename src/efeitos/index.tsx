// Acabamento da seção 5.2 da skill: legenda palavra a palavra, HUD com mask reveal e split text,
// grão, vinheta, glow, e as transições (wipe, match cut por íris, glitch só na virada).
import React from "react";
import { AbsoluteFill, interpolate, random, useCurrentFrame, useVideoConfig, Easing } from "remotion";
import "@fontsource/inter/900.css";

const FONTE = "Inter, 'Arial Black', sans-serif";
const easy = Easing.bezier(0.45, 0, 0.55, 1); // ease in-out: nada começa ou para seco

export interface Palavra { texto: string; inicio: number; fim: number } // quadros absolutos

// Legenda queimada: até 3 palavras, a palavra falada em amarelo. Fica na faixa da legenda da planta.
export const Legenda: React.FC<{ palavras: Palavra[]; faixa: [number, number] }> = ({ palavras, faixa }) => {
  const f = useCurrentFrame();
  const { height } = useVideoConfig();
  const i = palavras.findIndex((p) => f >= p.inicio && f < p.fim);
  if (i < 0) return null;
  const grupo = Math.floor(i / 3) * 3;
  const visiveis = palavras.slice(grupo, grupo + 3);
  const atual = palavras[i];
  const pop = interpolate(f - atual.inicio, [0, 4], [0.86, 1], { extrapolateRight: "clamp", easing: easy });
  return (
    <AbsoluteFill style={{ top: height * faixa[0], height: height * (faixa[1] - faixa[0]), alignItems: "center", justifyContent: "center" }}>
      <div style={{ display: "flex", gap: 22, flexWrap: "wrap", justifyContent: "center", maxWidth: "88%" }}>
        {visiveis.map((p, k) => {
          const ativa = p === atual;
          return (
            <span key={k} style={{ fontFamily: FONTE, fontWeight: 900, fontSize: 92, lineHeight: 1.05, textTransform: "uppercase", color: ativa ? "#FFD21F" : "#ffffff", WebkitTextStroke: "10px #111", paintOrder: "stroke fill", transform: `scale(${ativa ? pop : 1})`, textShadow: "0 8px 0 rgba(0,0,0,0.35)" }}>
              {p.texto}
            </span>
          );
        })}
      </div>
    </AbsoluteFill>
  );
};

// HUD: caixa da planta (fração da tela). Texto entra com mask reveal e split text.
export const HudTexto: React.FC<{ caixa: [number, number, number, number]; texto: string; inicio: number }> = ({ caixa, texto, inicio }) => {
  const f = useCurrentFrame() - inicio;
  const { width, height } = useVideoConfig();
  const [x0, y0, x1, y1] = caixa;
  const w = (x1 - x0) * width, h = (y1 - y0) * height;
  const fundo = interpolate(f, [0, 8], [0, 1], { extrapolateLeft: "clamp", extrapolateRight: "clamp", easing: easy });
  const palavras = texto.split(" ");
  return (
    <div style={{ position: "absolute", left: x0 * width, top: y0 * height, width: w, height: h, display: "flex", alignItems: "center", justifyContent: "center", overflow: "hidden" }}>
      <div style={{ position: "absolute", inset: 0, background: "#FFD21F", border: "8px solid #111", borderRadius: 18, transform: `scaleX(${fundo})`, transformOrigin: "left", boxShadow: "0 0 40px rgba(255,210,31,0.55)" }} />
      <div style={{ position: "relative", display: "flex", gap: 18 }}>
        {palavras.map((p, k) => {
          const atraso = 6 + k * 4;
          const y = interpolate(f, [atraso, atraso + 8], [h, 0], { extrapolateLeft: "clamp", extrapolateRight: "clamp", easing: easy });
          return (
            <span key={k} style={{ fontFamily: FONTE, fontWeight: 900, fontSize: Math.min(h * 0.56, (w * 0.86) / (Math.max(3, texto.length) * 0.66)), color: "#111", transform: `translateY(${y}px)`, display: "inline-block" }}>
              {p}
            </span>
          );
        })}
      </div>
    </div>
  );
};

// Etiqueta curta no corte ("VIRA VIDRO NOVO"): aparece acima da faixa da legenda, com mask reveal.
export const Etiqueta: React.FC<{ texto: string; inicio: number; y?: number }> = ({ texto, inicio, y = 0.5 }) => {
  const f = useCurrentFrame() - inicio;
  const { height } = useVideoConfig();
  const rev = interpolate(f, [4, 14], [100, 0], { extrapolateLeft: "clamp", extrapolateRight: "clamp", easing: easy });
  return (
    <AbsoluteFill style={{ top: height * y, height: 140, alignItems: "center" }}>
      <div style={{ clipPath: `inset(0 ${rev}% 0 0)`, background: "#111", padding: "14px 34px", borderRadius: 12 }}>
        <span style={{ fontFamily: FONTE, fontWeight: 900, fontSize: 64, color: "#FFD21F", letterSpacing: 2 }}>{texto}</span>
      </div>
    </AbsoluteFill>
  );
};

// Grão: tira a cara de digital. Muda a cada quadro, determinístico pela semente.
export const Grao: React.FC = () => {
  const f = useCurrentFrame();
  return (
    <AbsoluteFill style={{ pointerEvents: "none", mixBlendMode: "overlay", opacity: 0.16 }}>
      <svg width="100%" height="100%">
        <filter id="g">
          <feTurbulence type="fractalNoise" baseFrequency="0.9" numOctaves="2" seed={f % 97} />
          <feColorMatrix type="saturate" values="0" />
        </filter>
        <rect width="100%" height="100%" filter="url(#g)" />
      </svg>
    </AbsoluteFill>
  );
};

export const Vinheta: React.FC = () => <AbsoluteFill style={{ pointerEvents: "none", background: "radial-gradient(ellipse at 50% 45%, rgba(0,0,0,0) 55%, rgba(0,0,0,0.38) 100%)" }} />;

// Glitch: picota o quadro nos primeiros quadros da virada (no máximo 1 por episódio).
export const Glitch: React.FC<{ inicio: number; children: React.ReactNode }> = ({ inicio, children }) => {
  const f = useCurrentFrame() - inicio;
  const ativo = f >= 0 && f < 9;
  if (!ativo) return <>{children}</>;
  const faixas = 7;
  return (
    <AbsoluteFill>
      {Array.from({ length: faixas }).map((_, i) => {
        const dx = (random(`g${f}-${i}`) - 0.5) * 120 * (1 - f / 9);
        return (
          <AbsoluteFill key={i} style={{ clipPath: `inset(${(i / faixas) * 100}% 0 ${100 - ((i + 1) / faixas) * 100}% 0)`, transform: `translateX(${dx}px)`, filter: i % 2 ? "hue-rotate(40deg) saturate(1.6)" : undefined }}>
            {children}
          </AbsoluteFill>
        );
      })}
    </AbsoluteFill>
  );
};

// Máscara de entrada da cena nova sobre a anterior (a anterior continua renderizada por baixo).
export function mascaraDeEntrada(tipo: "wipe" | "match" | "chicote" | "zoom", progresso: number): React.CSSProperties {
  const p = easy(Math.min(1, Math.max(0, progresso)));
  // chicote: a imagem nova entra varrendo de lado com rastro de movimento (whip pan)
  if (tipo === "chicote") return { transform: `translateX(${(1 - p) * 100}%)`, filter: `blur(${(1 - p) * 28}px)` };
  // zoom: a imagem nova chega de perto e assenta (punch in)
  if (tipo === "zoom") return { transform: `scale(${1 + (1 - p) * 0.6})`, filter: `blur(${(1 - p) * 14}px)`, opacity: Math.min(1, p * 2.5) };
  if (tipo === "wipe") return { clipPath: `polygon(${100 - p * 130}% 0, 100% 0, 100% 100%, ${130 - p * 130}% 100%)` };
  return { clipPath: `circle(${p * 120}% at 50% 42%)` };
}

export const TRANSICAO_QUADROS = 14;

// Assinatura visual do canal: textura de papel pintado (pontilhado de impressão + fibras), bem sutil,
// que separa o visual do canal do 3D liso dos canais de referência.
export const PapelPintado: React.FC = () => (
  <AbsoluteFill style={{ pointerEvents: "none", mixBlendMode: "multiply", opacity: 0.2, backgroundImage: "radial-gradient(circle at 1px 1px, rgba(60,30,10,0.55) 0.8px, transparent 1.3px), repeating-linear-gradient(112deg, rgba(120,80,40,0.10) 0px, rgba(120,80,40,0.10) 1px, transparent 1px, transparent 7px)", backgroundSize: "7px 7px, 100% 100%" }} />
);
