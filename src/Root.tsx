import React from "react";
import { Composition } from "remotion";
import { Episodio, EpisodioProps } from "./Episodio";
import { EPISODIOS } from "./episodios";

// 9:16, 1080x1920, 30 fps (formato fixo da skill, seção 6)
export const Root: React.FC = () => (
  <>
    {EPISODIOS.map((e) => {
      const quadros = e.planta.cenas.reduce((s, c) => s + Math.round(c.duracao * e.ep.fps), 0);
      return (
        <Composition<any, EpisodioProps>
          key={e.id}
          id={e.id}
          component={Episodio as any}
          durationInFrames={quadros}
          fps={e.ep.fps}
          width={1080}
          height={1920}
          defaultProps={{ pasta: e.pasta, planta: e.planta, ep: e.ep, legenda: true, grao: true }}
        />
      );
    })}
  </>
);
