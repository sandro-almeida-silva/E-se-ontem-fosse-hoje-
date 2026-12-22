// Composição do episódio: monta as cenas na ordem da planta, com transições, legenda, HUD e acabamento.
import React from "react";
import { AbsoluteFill, Audio, Sequence, staticFile, useCurrentFrame } from "remotion";
import { CameraMotionBlur } from "@remotion/motion-blur";
import type { Episodio as Ep, Planta } from "./nucleo/planta";
import { linhaDoTempo } from "./nucleo/tempo";
import { Cena3D } from "./nucleo/Cena3D";
import { Etiqueta, Glitch, Grao, HudTexto, Legenda, mascaraDeEntrada, Palavra, PapelPintado, TRANSICAO_QUADROS, Vinheta } from "./efeitos";

export type EpisodioProps = { pasta: string; planta: Planta; ep: Ep; legenda?: boolean; grao?: boolean; desfoqueMovimento?: number } & Record<string, unknown>;

// Tempos das palavras: usa os tempos reais da voz quando existem; senão, distribui cada frase
// pelas cenas dela, proporcional ao tamanho das palavras (pausa curta entre frases).
export function palavrasDaLegenda(planta: Planta, ep: Ep, fps: number): Palavra[] {
  if (ep.tempos?.length) return ep.tempos.map((p) => ({ texto: p.palavra, inicio: Math.round(p.inicio * fps), fim: Math.round(p.fim * fps) }));
  const linha = linhaDoTempo(planta.cenas, fps);
  const saida: Palavra[] = [];
  const frases = [...new Set(planta.cenas.map((c) => c.frase))];
  for (const fr of frases) {
    const trechos = linha.filter((l) => l.cena.frase === fr);
    const ini = trechos[0].inicio + 4;
    const fim = trechos[trechos.length - 1].inicio + trechos[trechos.length - 1].quadros - 6;
    const palavras = (ep.roteiro[fr - 1] ?? "").split(/\s+/).filter(Boolean);
    const pesos = palavras.map((p) => p.length + 2);
    const total = pesos.reduce((a, b) => a + b, 0);
    let q = ini;
    palavras.forEach((p, k) => {
      const d = ((fim - ini) * pesos[k]) / total;
      saida.push({ texto: p, inicio: Math.round(q), fim: Math.round(q + d) });
      q += d;
    });
  }
  return saida;
}

export const Episodio: React.FC<EpisodioProps> = ({ pasta, planta, ep, legenda = true, grao = true, desfoqueMovimento = 0 }) => {
  const frame = useCurrentFrame();
  const fps = ep.fps;
  const linha = linhaDoTempo(planta.cenas, fps);
  const palavras = palavrasDaLegenda(planta, ep, fps);
  const faixa = (planta.quadro?.faixaLegenda ?? [0.62, 0.78]) as [number, number];

  return (
    <AbsoluteFill style={{ background: "#000" }}>
      {linha.map((l, i) => {
        const meta = ep.cenas[String(l.cena.n)] ?? { luz: "amanhecer" };
        const prox = linha[i + 1];
        const proxTr = prox ? ep.cenas[String(prox.cena.n)]?.transicao : undefined;
        // se a próxima entra com wipe ou match, esta cena continua por baixo durante a transição
        const extra = proxTr === "wipe" || proxTr === "match" ? TRANSICAO_QUADROS : 0;
        const tr = meta.transicao ?? "corte";
        const local = frame - l.inicio;
        const estilo = (tr === "wipe" || tr === "match") && local < TRANSICAO_QUADROS ? mascaraDeEntrada(tr, local / TRANSICAO_QUADROS) : undefined;
        const conteudo = (
          <AbsoluteFill style={estilo}>
            {desfoqueMovimento > 0 ? (
              // Desfoque de movimento por subquadros (câmera e braços). Custo: cada amostra renderiza a cena de novo.
              // Uso: npm run render -- ep-12 out/x.mp4 --props='{"desfoqueMovimento":3}'
              <CameraMotionBlur samples={desfoqueMovimento} shutterAngle={180}>
                <Cena3D planta={planta} ep={ep} cena={l.cena} quadros={l.quadros} />
              </CameraMotionBlur>
            ) : (
              <Cena3D planta={planta} ep={ep} cena={l.cena} quadros={l.quadros} />
            )}
            {(l.cena.hud ?? []).map((h) => {
              const texto = meta.textos?.[h.id];
              return texto ? <HudTexto key={h.id} caixa={h.caixa} texto={texto} inicio={0} /> : null;
            })}
            {meta.etiqueta && <Etiqueta texto={meta.etiqueta} inicio={0} y={0.25} />}
          </AbsoluteFill>
        );
        return (
          <Sequence key={l.cena.n} from={l.inicio} durationInFrames={l.quadros + extra} name={`c${l.cena.n} F${l.cena.frase} ${l.cena.escala}`} layout="none">
            <AbsoluteFill style={{ zIndex: i }}>{tr === "glitch" ? <Glitch inicio={0}>{conteudo}</Glitch> : conteudo}</AbsoluteFill>
          </Sequence>
        );
      })}
      <AbsoluteFill style={{ zIndex: 1000 }}>
        <PapelPintado />
        <Vinheta />
        {grao && <Grao />}
        {legenda && <Legenda palavras={palavras} faixa={faixa} />}
      </AbsoluteFill>
      {ep.narracao && <Audio src={staticFile(`${pasta}/${ep.narracao}`)} />}
      {ep.trilha && <Audio src={staticFile(`${pasta}/${ep.trilha}`)} volume={Math.pow(10, (ep.trilhaVolumeDb ?? -7) / 20)} />}
    </AbsoluteFill>
  );
};
