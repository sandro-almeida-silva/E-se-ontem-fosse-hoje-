// Renderiza UMA cena da planta: cenário, objetos, personagens, luz e câmera.
// Tudo é função pura do quadro: qualquer quadro pode ser renderizado sozinho (prova de quadros).
import React, { useLayoutEffect } from "react";
import { ThreeCanvas } from "@remotion/three";
import { useThree } from "@react-three/fiber";
import { useCurrentFrame, useVideoConfig } from "remotion";
import * as THREE from "three";
import type { Cena, Cenario, Episodio, Luz, Objeto, Planta } from "./planta";
import { cameraEm, comprimentoCaminho, fracaoAndada, objetoEm, posAtor, respiracao } from "./tempo";
import { componenteDoTipo } from "../biblioteca/objetos";
import { Personagem } from "../biblioteca/personagens/Personagem";
import { PALETA, useToon } from "../biblioteca/estilo";
import { PosProducao } from "./PosProducao";

const LUZES: Record<Luz, { ceu: string; amb: number; ambCor: string; sol: number; solCor: string; solPos: [number, number, number]; neblina: string }> = {
  madrugada: { ceu: "#1b2745", amb: 0.8, ambCor: "#8a8fb8", sol: 0.25, solCor: "#9fb4ff", solPos: [-6, 9, 4], neblina: "#1b2745" },
  amanhecer: { ceu: "#9fb8d8", amb: 0.9, ambCor: "#c8d3ea", sol: 1.2, solCor: "#ffc89a", solPos: [12, 4, -8], neblina: "#c9cfdc" },
  sol_duro: { ceu: "#8fc3ea", amb: 0.75, ambCor: "#e6eefc", sol: 2.6, solCor: "#fff0d2", solPos: [14, 7, 3], neblina: "#cfe2f2" },
  fria: { ceu: "#d7e3ea", amb: 1.25, ambCor: "#e6f2ff", sol: 0.6, solCor: "#e8f4ff", solPos: [0, 10, 4], neblina: "#d7e3ea" },
  dourado: { ceu: "#f3b57a", amb: 0.85, ambCor: "#ffd9b0", sol: 2.2, solCor: "#ffb469", solPos: [14, 3.5, 10], neblina: "#f1c79c" },
  nublado: { ceu: "#a9adb0", amb: 1.1, ambCor: "#d9dcde", sol: 0.5, solCor: "#e2e4e6", solPos: [3, 10, 5], neblina: "#a9adb0" },
};

function basesDosObjetos(c: Cenario) {
  const base: Record<string, number> = {};
  const pend = [...c.objetos];
  let guarda = 0;
  while (pend.length && guarda++ < 500) {
    const o = pend.shift()!;
    if (o.sobre && o.sobre !== "chao" && base[o.sobre] === undefined) { pend.push(o); continue; }
    const apoio = o.sobre && o.sobre !== "chao" ? c.objetos.find((x) => x.id === o.sobre)! : null;
    base[o.id] = o.base ?? (apoio ? base[apoio.id] + apoio.tamanho[2] : 0);
  }
  return base;
}

export function acaoEm(a: { acao?: string; sequencia?: { t: number; acao: string }[] }, t: number): string | undefined {
  if (!a.sequencia?.length) return a.acao;
  let atual = a.acao;
  for (const p of a.sequencia) if (t >= p.t) atual = p.acao;
  return atual;
}

// Expressão e olhar ativos no instante t (a sequência pode trocar os dois junto com a ação)
export function rostoEm(a: { expressao?: string; olhar?: string; sequencia?: { t: number; expressao?: string; olhar?: string }[] }, t: number): { expressao?: string; olhar?: string } {
  let e = a.expressao, o = a.olhar;
  for (const p of a.sequencia ?? []) if (t >= p.t) { if (p.expressao) e = p.expressao; if (p.olhar) o = p.olhar; }
  return { expressao: e, olhar: o };
}

// Ação anterior e quanto da transição (0.45 s) já passou: o Personagem mistura as duas poses
export function transicaoEm(a: { acao?: string; sequencia?: { t: number; acao: string }[] }, t: number, dur: number): { ant?: string; mistura: number } {
  if (!a.sequencia?.length) return { mistura: 1 };
  let ant: string | undefined = a.acao, atual = a.acao, tIni = 0;
  for (const p of a.sequencia) if (t >= p.t) { ant = atual; atual = p.acao; tIni = p.t; }
  if (tIni === 0) return { mistura: 1 };
  return { ant, mistura: Math.min(1, ((t - tIni) * dur) / 0.45) };
}

// Poeira flutuando no ar (camada de ambiente): pontos pequenos subindo devagar, determinísticos por quadro.
const Poeira: React.FC<{ c: Cenario; segundos: number }> = ({ c, segundos }) => {
  const n = 90;
  const { x, z } = c.limites;
  const pts = React.useMemo(() => Array.from({ length: n }, (_, i) => {
    const r = (k: number) => { const v = Math.sin(i * 127.1 + k * 311.7) * 43758.5453; return v - Math.floor(v); };
    return { x: x[0] + r(1) * (x[1] - x[0]), y: r(2) * 2.4, z: Math.max(z[0], -3) + r(3) * (z[1] - Math.max(z[0], -3)), v: 0.02 + r(4) * 0.05, f: r(5) * 6 };
  }), [x, z]);
  return (
    <group>
      {pts.map((p, i) => (
        <mesh key={i} position={[p.x + Math.sin(segundos * 0.4 + p.f) * 0.15, (p.y + segundos * p.v) % 2.4, p.z + Math.cos(segundos * 0.3 + p.f) * 0.15]}>
          <sphereGeometry args={[0.012, 6, 4]} />
          <meshBasicMaterial color="#fff6dc" transparent opacity={0.55} toneMapped={false} />
        </mesh>
      ))}
    </group>
  );
};

const Camera: React.FC<{ cena: Cena; t: number; segundos: number }> = ({ cena, t, segundos }) => {
  const { camera, size } = useThree();
  useLayoutEffect(() => {
    const q = cameraEm(cena.camera.pontos, t);
    const b = respiracao(segundos, cena.n);
    const cam = camera as THREE.PerspectiveCamera;
    cam.position.set(q.pos[0] + b[0], q.pos[1] + b[1], q.pos[2] + b[2]);
    cam.fov = q.fov;
    cam.aspect = size.width / size.height;
    cam.near = 0.05;
    cam.far = 400;
    cam.up.set(0, 1, 0);
    cam.lookAt(q.alvo[0], q.alvo[1], q.alvo[2]);
    if (q.roll) cam.rotateZ((q.roll * Math.PI) / 180);
    cam.updateProjectionMatrix();
  }, [camera, size, cena, t, segundos]);
  return null;
};

const Sala: React.FC<{ c: Cenario; luz: Luz }> = ({ c, luz }) => {
  const { x, z } = c.limites;
  const w = x[1] - x[0], d = z[1] - z[0], cx = (x[0] + x[1]) / 2, cz = (z[0] + z[1]) / 2;
  const chao = useToon(c.externo ? PALETA.terra : luz === "fria" ? "#cfc9bf" : "#a47c57");
  const parede = useToon(luz === "fria" ? "#e8ecee" : "#e7d6b8");
  const teto = useToon("#d9c9aa");
  if (c.externo)
    return (
      <group>
        <mesh material={chao} rotation={[-Math.PI / 2, 0, 0]} position={[cx, 0, cz]} receiveShadow>
          <planeGeometry args={[w + 160, d + 160]} />
        </mesh>
        {/* morros ao longe para dar profundidade (parallax natural do 3D) */}
        {[-1, 0, 1, 2].map((i) => (
          <mesh key={i} position={[cx - 70 + i * 10, -4, cz + i * 45 - 40]} scale={[30, 14, 30]}>
            <sphereGeometry args={[1, 18, 10]} />
            <meshToonMaterial color={PALETA.grama} />
          </mesh>
        ))}
      </group>
    );
  const h = c.alturaTeto ?? 2.8;
  return (
    <group>
      <mesh material={chao} rotation={[-Math.PI / 2, 0, 0]} position={[cx, 0, cz]} receiveShadow>
        <planeGeometry args={[w, d]} />
      </mesh>
      <mesh material={teto} rotation={[Math.PI / 2, 0, 0]} position={[cx, h, cz]}>
        <planeGeometry args={[w, d]} />
      </mesh>
      {[
        [cx, h / 2, z[0], 0, w],
        [cx, h / 2, z[1], Math.PI, w],
        [x[0], h / 2, cz, Math.PI / 2, d],
        [x[1], h / 2, cz, -Math.PI / 2, d],
      ].map(([px, py, pz, ry, lw], i) => (
        <mesh key={i} material={parede} position={[px, py, pz]} rotation={[0, ry, 0]} receiveShadow>
          <planeGeometry args={[lw, h]} />
        </mesh>
      ))}
      {/* rodapé: marca onde a parede encontra o chão e ajuda a ler a escala */}
      {[
        [cx, 0.05, z[0] + 0.01, 0, w],
        [x[0] + 0.01, 0.05, cz, Math.PI / 2, d],
        [x[1] - 0.01, 0.05, cz, -Math.PI / 2, d],
      ].map(([px, py, pz, ry, lw], i) => (
        <mesh key={"r" + i} position={[px, py, pz]} rotation={[0, ry, 0]}>
          <planeGeometry args={[lw, 0.1]} />
          <meshBasicMaterial color="#6b4526" />
        </mesh>
      ))}
    </group>
  );
};

const ObjetoNaCena: React.FC<{ o: Objeto; base: number; segundos: number; ep: Episodio; centro: [number, number] }> = ({ o, base, segundos, ep, centro }) => {
  const Comp = componenteDoTipo(o.tipo);
  const extra = ep.objetos?.[o.id] ?? {};
  const normal: [number, number] = [Math.sign(centro[0] - o.centro[0]) || 1, Math.sign(centro[1] - o.centro[1]) || 1];
  return (
    <group position={[o.centro[0], base, o.centro[1]]} rotation={[0, ((o.rotacao ?? 0) * Math.PI) / 180, 0]}>
      <Comp id={o.id} tam={o.tamanho} cor={extra.cor} texto={extra.texto} segundos={segundos} assento={o.assento} normal={normal} />
    </group>
  );
};

export const Cena3D: React.FC<{ planta: Planta; ep: Episodio; cena: Cena; quadros: number }> = ({ planta, ep, cena, quadros }) => {
  const frame = useCurrentFrame();
  const { width, height, fps } = useVideoConfig();
  const t = Math.min(1, frame / Math.max(1, quadros - 1));
  const segundos = frame / fps;
  const c = planta.cenarios[cena.cenario];
  const luz = ep.cenas[String(cena.n)]?.luz ?? "amanhecer";
  const L = LUZES[luz];
  const bases = basesDosObjetos(c);
  const centro: [number, number] = [(c.limites.x[0] + c.limites.x[1]) / 2, (c.limites.z[0] + c.limites.z[1]) / 2];
  const dur = cena.duracao;
  // ponto de foco da lente: cabeça do principal, senão o objeto em foco, senão o alvo da câmera
  const focoPonto = ((): [number, number, number] => {
    const pr = cena.atores.find((a) => a.id === (cena.principal ?? (String(cena.foco).startsWith("maos:") ? String(cena.foco).slice(5) : undefined)));
    const fo = c.objetos.find((o) => o.id === cena.foco);
    if (fo) return [fo.centro[0], bases[fo.id] + fo.tamanho[2] / 2, fo.centro[1]];
    if (pr) { const [x, z] = posAtor(pr, t); const h = planta.personagens[pr.id].altura * (pr.pose === "sentado" ? 0.72 : 1); return [x, h * (String(cena.foco).startsWith("maos:") ? 0.8 : 0.9), z]; }
    return cameraEm(cena.camera.pontos, t).alvo;
  })();

  return (
    <ThreeCanvas width={width} height={height} shadows gl={{ antialias: true, preserveDrawingBuffer: true }} camera={{ fov: 45, position: [0, 1.6, 5] }} style={{ background: L.ceu }}>
      <color attach="background" args={[L.ceu]} />
      <fog attach="fog" args={[L.neblina, c.externo ? 18 : 12, c.externo ? 90 : 40]} />
      <Camera cena={cena} t={t} segundos={segundos} />
      <hemisphereLight args={[L.ambCor, "#6b5b4a", L.amb]} />
      <directionalLight position={[centro[0] + L.solPos[0], L.solPos[1], centro[1] + L.solPos[2]]} intensity={L.sol} color={L.solCor} castShadow shadow-mapSize-width={1024} shadow-mapSize-height={1024} shadow-camera-left={-14} shadow-camera-right={14} shadow-camera-top={14} shadow-camera-bottom={-14} shadow-bias={-0.0005} />
      <PosProducao cena={cena} foco={focoPonto} luz={luz} />
      <Sala c={c} luz={luz} />
      {!c.externo && <Poeira c={c} segundos={segundos} />}
      {c.objetos.map((o) => {
        const e = objetoEm(o, bases[o.id], cena.objetosMov?.[o.id], t);
        if (e.naMao) return null;
        return <ObjetoNaCena key={o.id} o={{ ...o, centro: e.centro, rotacao: e.rotacao }} base={e.base} segundos={segundos} ep={ep} centro={centro} />;
      })}
      {cena.atores.map((a, i) => {
        const ficha = planta.personagens[a.id];
        const visual = ep.visual[a.id];
        const [x, z] = posAtor(a, t);
        const L = comprimentoCaminho(a);
        const percorrido = L * fracaoAndada(a, t);
        const dt = 1 / Math.max(1, quadros);
        const [x2, z2] = posAtor(a, Math.min(1, t + dt));
        const v = Math.hypot(x2 - x, z2 - z) / (dur * dt);
        // direção: andando olha para onde vai; parado olha para o foco, o assento ou a câmera
        let alvoX: number, alvoZ: number;
        if (v > 0.08) { alvoX = x + (x2 - x) * 50; alvoZ = z + (z2 - z) * 50; }
        else {
          const focoObj = c.objetos.find((o) => o.id === cena.foco) ?? c.objetos.filter((o) => o.tipo !== "casa_terrea" && o.tipo !== "placa").sort((p, q) => Math.hypot(p.centro[0] - x, p.centro[1] - z) - Math.hypot(q.centro[0] - x, q.centro[1] - z))[0];
          const perto = focoObj && Math.hypot(focoObj.centro[0] - x, focoObj.centro[1] - z) < 1.3;
          const q = cameraEm(cena.camera.pontos, t);
          const olha = a.olhaPara === undefined ? undefined : typeof a.olhaPara === "string" ? (() => { const o = cena.atores.find((b) => b.id === a.olhaPara); return o ? posAtor(o, t) : undefined; })() : a.olhaPara;
          if (olha && a.pose !== "sentado") { alvoX = olha[0]; alvoZ = olha[1]; }
          else if (a.pose === "sentado") { const s = c.objetos.find((o) => o.id === a.assento)!; alvoX = x - (s.rotacao ? 0 : 0); alvoZ = z - 1; }
          else if (perto && cena.escala === "detalhe" && !String(cena.foco).startsWith("maos:")) { alvoX = focoObj.centro[0]; alvoZ = focoObj.centro[1]; }
          // perto de algo e fora do detalhe: três quartos (70% para a câmera, 30% para o objeto), rosto sempre legível
          else if (perto) { alvoX = focoObj.centro[0] * 0.3 + q.pos[0] * 0.7; alvoZ = focoObj.centro[1] * 0.3 + q.pos[2] * 0.7; }
          else { alvoX = q.pos[0]; alvoZ = q.pos[2]; }
        }
        const rumo = Math.atan2(alvoX - x, alvoZ - z);
        const assento = a.pose === "sentado" ? c.objetos.find((o) => o.id === a.assento)?.assento : undefined;
        const rs = rostoEm(a, t);
        let olharX = 0, olharY = 0;
        if (rs.olhar === "baixo") olharY = -1; else if (rs.olhar === "cima") olharY = 1;
        else if (rs.olhar === "esquerda") olharX = 1; else if (rs.olhar === "direita") olharX = -1;
        else if (rs.olhar && rs.olhar !== "camera") {
          const o = cena.atores.find((b) => b.id === rs.olhar);
          if (o) { const [ox, oz] = posAtor(o, t); const ang = Math.atan2(ox - x, oz - z) - rumo; olharX = Math.max(-1, Math.min(1, Math.sin(ang) * 1.6)); }
        }
        const carregado = c.objetos.find((o) => objetoEm(o, bases[o.id], cena.objetosMov?.[o.id], t).naMao === a.id);
        const carrega = carregado ? (
          <group position={[0, -carregado.tamanho[2] * 0.45, 0.04]}>
            <ObjetoNaCena o={{ ...carregado, centro: [0, 0], rotacao: 0 }} base={0} segundos={segundos} ep={ep} centro={[0, 1]} />
          </group>
        ) : undefined;
        return (
          <group key={a.id} position={[x, 0, z]} rotation={[0, rumo, 0]}>
            <Personagem ficha={ficha} visual={visual} acao={acaoEm(a, t)} acaoAnt={transicaoEm(a, t, cena.duracao).ant} mistura={transicaoEm(a, t, cena.duracao).mistura} tela={ep.cenas[String(cena.n)]?.telas?.[a.id]} sentado={a.pose === "sentado"} alturaAssento={assento} segundos={segundos} andando={percorrido} velocidade={v} semente={i + cena.n} carrega={carrega} expressao={rs.expressao} olharX={olharX} olharY={olharY} />
          </group>
        );
      })}
    </ThreeCanvas>
  );
};
