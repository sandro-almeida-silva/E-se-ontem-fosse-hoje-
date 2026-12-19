// Pós-produção dentro do three.js: desfoque de lente real (foco no personagem principal),
// brilho só no que emite luz, tone mapping neutro e correção de cor por luz do ato.
// Lente e cor vêm da skill aberta claude-animated-shorts (MIT), em src/vendor.
import React, { useEffect, useLayoutEffect, useMemo } from "react";
import { useThree } from "@react-three/fiber";
import { EffectComposer } from "@react-three/postprocessing";
import { BlendFunction, BloomEffect, ToneMappingEffect, ToneMappingMode } from "postprocessing";
import * as THREE from "three";
import { LensBlur } from "../vendor/claude-animated-shorts/lensblur";
import { GradeEffect, GRADES } from "../vendor/claude-animated-shorts/grade";
import type { Cena, Luz, Vec3 } from "./planta";

// Quanto o fundo desfoca por escala de plano (raio do disco no infinito, px em 1080x1920).
// Skill 5.1: "desfoque maior quanto mais fechado o plano".
const DESFOQUE: Record<Cena["escala"], number> = { aberto: 3, medio: 7, close: 13, detalhe: 16 };

export const PosProducao: React.FC<{ cena: Cena; foco: Vec3; luz: Luz }> = ({ cena, foco, luz }) => {
  const { camera } = useThree();
  const fx = useMemo(
    () => ({
      lens: new LensBlur({ maxCoC: 22, nearScale: 1.2 }),
      bloom: new BloomEffect({ blendFunction: BlendFunction.ADD, intensity: 0.45, luminanceThreshold: 0.95, luminanceSmoothing: 0.2, mipmapBlur: true, levels: 5, radius: 0.55 }),
      tone: new ToneMappingEffect({ mode: ToneMappingMode.NEUTRAL }),
      grade: new GradeEffect(luz === "dourado" || luz === "amanhecer" ? GRADES.golden : GRADES.day, luz === "fria" ? 0.6 : 0.9),
    }),
    [luz]
  );
  // Ao trocar de cena o EffectComposer já descarta os efeitos; descartar de novo quebrava o render
// na desmontagem (quadro 99 do ep. 10). Aqui só tentamos, sem deixar o erro derrubar o vídeo.
  useEffect(() => () => { for (const f of [() => fx.lens.dispose(), () => fx.bloom.dispose(), () => fx.grade.dispose()]) { try { f(); } catch { /* já descartado */ } } }, [fx]);
  useLayoutEffect(() => {
    const cam = camera as THREE.PerspectiveCamera;
    const frente = new THREE.Vector3();
    cam.getWorldDirection(frente);
    const d = new THREE.Vector3(...foco).sub(cam.position).dot(frente);
    fx.lens.focus = Math.max(0.3, d);
    fx.lens.cInf = DESFOQUE[cena.escala];
  });
  return (
    <EffectComposer multisampling={4} enableNormalPass={false}>
      <primitive object={fx.lens.pre} dispose={null} />
      <primitive object={fx.lens.main} dispose={null} />
      <primitive object={fx.bloom} dispose={null} />
      <primitive object={fx.tone} dispose={null} />
      <primitive object={fx.grade} dispose={null} />
    </EffectComposer>
  );
};
