// Estilo do canal: personagens e objetos com contorno grosso de tinta, num mundo 3D pintado.
// O contorno é feito pela técnica de casco invertido: uma cópia da malha, um pouco maior,
// desenhada só pelo lado de dentro (BackSide) em quase preto.
import React, { useMemo } from "react";
import * as THREE from "three";

const GRADIENTE = (() => {
  // 3 faixas de sombra: o "pintado à mão" do toon shading
  const dados = new Uint8Array([90, 170, 255]);
  const t = new THREE.DataTexture(dados, 3, 1, THREE.RedFormat);
  t.minFilter = THREE.NearestFilter;
  t.magFilter = THREE.NearestFilter;
  t.needsUpdate = true;
  return t;
})();

const TINTA = "#1d1612";

export const useToon = (cor: string, emissivo?: string, plano?: boolean) =>
  useMemo(() => {
    // plano = sem luz de cena (rostos puros, como nos personagens do Ricks Clips)
    if (plano) return new THREE.MeshBasicMaterial({ color: cor }) as unknown as THREE.MeshToonMaterial;
    const m = new THREE.MeshToonMaterial({ color: cor, gradientMap: GRADIENTE });
    if (emissivo) {
      m.emissive = new THREE.Color(emissivo);
      m.emissiveIntensity = 0.9;
    }
    return m;
  }, [cor, emissivo, plano]);

const MAT_CONTORNO = new THREE.MeshBasicMaterial({ color: TINTA, side: THREE.BackSide });

type Geo = "caixa" | "cilindro" | "esfera" | "capsula" | "cone" | "toro";

export interface PecaProps {
  geo: Geo;
  args: number[];
  cor: string;
  pos?: [number, number, number];
  rot?: [number, number, number];
  esc?: [number, number, number];
  contorno?: number; // espessura relativa do contorno (0 desliga)
  emissivo?: string;
  sombra?: boolean;
  plano?: boolean;
}

function geometria(geo: Geo, args: number[]) {
  switch (geo) {
    case "caixa":
      return <boxGeometry args={args as [number, number, number]} />;
    case "cilindro":
      return <cylinderGeometry args={[args[0], args[1], args[2], 20]} />;
    case "esfera":
      return <sphereGeometry args={[args[0], 24, 16]} />;
    case "capsula":
      return <capsuleGeometry args={[args[0], args[1], 6, 16]} />;
    case "cone":
      return <coneGeometry args={[args[0], args[1], 20]} />;
    case "toro":
      return <torusGeometry args={[args[0], args[1], 8, 24, args[2] ?? Math.PI * 2]} />;
  }
}

// Uma peça = malha toon + contorno de tinta
export const Peca: React.FC<PecaProps> = ({ geo, args, cor, pos, rot, esc, contorno = 1, emissivo, sombra = true, plano }) => {
  const mat = useToon(cor, emissivo, plano);
  const k = 1 + 0.045 * contorno;
  return (
    <group position={pos} rotation={rot} scale={esc}>
      <mesh material={mat} castShadow={sombra} receiveShadow>
        {geometria(geo, args)}
      </mesh>
      {contorno > 0 && (
        <mesh material={MAT_CONTORNO} scale={[k, k, k]}>
          {geometria(geo, args)}
        </mesh>
      )}
    </group>
  );
};

// Caixa com contorno de espessura constante (casco em unidades absolutas, não proporcional):
// objetos grandes (casas, carroça) não ganham contorno gigante.
export const Bloco: React.FC<{ tam: [number, number, number]; cor: string; pos?: [number, number, number]; rot?: [number, number, number]; emissivo?: string; linha?: number }> = ({ tam, cor, pos, rot, emissivo, linha = 0.025 }) => {
  const mat = useToon(cor, emissivo);
  return (
    <group position={pos} rotation={rot}>
      <mesh material={mat} castShadow receiveShadow>
        <boxGeometry args={tam} />
      </mesh>
      <mesh material={MAT_CONTORNO}>
        <boxGeometry args={[tam[0] + linha * 2, tam[1] + linha * 2, tam[2] + linha * 2]} />
      </mesh>
    </group>
  );
};

export const PALETA = {
  madeira: "#9a6a3f",
  madeiraEscura: "#6b4526",
  barro: "#c07a4e",
  cal: "#efe6d2",
  telha: "#b5523a",
  vidro: "#dff1f5",
  leite: "#fbfaf4",
  metal: "#8f9aa3",
  terra: "#b89268",
  grama: "#7fa05a",
  ceuNoite: "#1c2a4a",
  ceuAmanhecer: "#f2b98b",
};
