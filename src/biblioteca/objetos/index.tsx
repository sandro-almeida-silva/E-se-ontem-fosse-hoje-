// Biblioteca de objetos reaproveitáveis entre episódios.
// Cada componente recebe o tamanho da planta [largura X, profundidade Z, altura] e desenha
// com a base em y = 0, centrado na origem. O motor só posiciona e gira o grupo.
// Objeto novo: crie o componente aqui e registre em OBJETOS. Tipo sem componente vira um bloco pintado.
import React, { useMemo } from "react";
import * as THREE from "three";
import { Bloco, Peca, PALETA, useToon } from "../estilo";

export interface ObjetoProps {
  id: string;
  tam: [number, number, number];
  cor?: string;
  texto?: string;
  segundos: number;
  assento?: number;
}

const Garrafa: React.FC<ObjetoProps> = ({ id, tam }) => {
  const [w, , h] = tam;
  const r = w / 2;
  const vazia = /vazia|trinc|padeiro|17|menino/.test(id) && !/cheia|mesa|tanque/.test(id);
  return (
    <group>
      <Peca geo="cilindro" args={[r * 0.95, r, h * 0.62]} pos={[0, h * 0.31, 0]} cor={PALETA.vidro} contorno={0.6} />
      {!vazia && <Peca geo="cilindro" args={[r * 0.8, r * 0.85, h * 0.55]} pos={[0, h * 0.3, 0]} cor={PALETA.leite} contorno={0} />}
      <Peca geo="cilindro" args={[r * 0.45, r * 0.9, h * 0.26]} pos={[0, h * 0.75, 0]} cor={PALETA.vidro} contorno={0.6} />
      <Peca geo="cilindro" args={[r * 0.5, r * 0.5, h * 0.06]} pos={[0, h * 0.91, 0]} cor={vazia ? PALETA.vidro : "#d6402b"} contorno={0.6} />
    </group>
  );
};

const Carroca: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d, h] = tam;
  const rRoda = h * 0.42;
  const altLeito = h * 0.55;
  return (
    <group>
      <Bloco tam={[w, 0.12, d]} pos={[0, altLeito, 0]} cor={PALETA.madeira} />
      {[-1, 1].map((s) => (
        <Bloco key={s} tam={[0.08, h - altLeito, d]} pos={[(s * (w - 0.08)) / 2, (altLeito + h) / 2, 0]} cor={PALETA.madeiraEscura} />
      ))}
      <Bloco tam={[w, h - altLeito, 0.08]} pos={[0, (altLeito + h) / 2, d / 2 - 0.04]} cor={PALETA.madeiraEscura} />
      {[-1, 1].map((s) => (
        <group key={"r" + s} position={[s * (w / 2 + 0.06), rRoda, d * 0.1]} rotation={[0, 0, Math.PI / 2]}>
          <Peca geo="cilindro" args={[rRoda, rRoda, 0.09]} cor={PALETA.madeiraEscura} />
          <Peca geo="cilindro" args={[rRoda * 0.25, rRoda * 0.25, 0.12]} cor={PALETA.metal} />
        </group>
      ))}
      {[-1, 1].map((s) => (
        <Bloco key={"v" + s} tam={[0.06, 0.06, d * 0.5]} pos={[s * w * 0.3, altLeito, -d * 0.62]} cor={PALETA.madeira} />
      ))}
    </group>
  );
};

const Burro: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const [w, d, h] = tam;
  const orelha = Math.sin(segundos * 2.3) * 0.18;
  const rabo = Math.sin(segundos * 3.1) * 0.35;
  const cinza = "#8d8a86";
  const corpoY = h * 0.55;
  return (
    <group>
      <Peca geo="capsula" args={[w * 0.45, d * 0.45]} rot={[Math.PI / 2, 0, 0]} pos={[0, corpoY, 0.05]} cor={cinza} />
      {[
        [-1, -1],
        [1, -1],
        [-1, 1],
        [1, 1],
      ].map(([sx, sz], i) => (
        <Peca key={i} geo="cilindro" args={[0.05, 0.045, corpoY]} pos={[sx * w * 0.22, corpoY / 2, sz * d * 0.28]} cor={cinza} />
      ))}
      <group position={[0, h * 0.78, -d * 0.42]} rotation={[0.5, 0, 0]}>
        <Peca geo="capsula" args={[w * 0.22, d * 0.18]} rot={[Math.PI / 2.4, 0, 0]} pos={[0, 0, -0.1]} cor={cinza} />
        <Peca geo="esfera" args={[w * 0.2]} pos={[0, -0.12, -0.3]} cor="#efece6" />
        {[-1, 1].map((s) => (
          <group key={s} position={[s * 0.07, 0.15, 0.02]} rotation={[-0.2 + (s > 0 ? orelha : -orelha), 0, s * 0.25]}>
            <Peca geo="capsula" args={[0.035, 0.2]} pos={[0, 0.12, 0]} cor={cinza} />
          </group>
        ))}
        <Peca geo="cilindro" args={[0.17, 0.2, 0.08]} pos={[0, 0.16, 0]} cor="#e0c06a" />
        {[-1, 1].map((s) => (
          <Peca key={"o" + s} geo="esfera" args={[0.035]} pos={[s * 0.09, 0.03, -0.12]} esc={[1, 0.45, 1]} cor="#1d1612" contorno={0} />
        ))}
      </group>
      <group position={[0, corpoY + 0.05, d * 0.48]} rotation={[0.6, rabo, 0]}>
        <Peca geo="capsula" args={[0.025, 0.35]} pos={[0, -0.18, 0]} cor={cinza} />
      </group>
      <Peca geo="cilindro" args={[0.05, 0.05, 0.08]} pos={[0, h * 0.62, -d * 0.36]} cor="#d4a13a" />
    </group>
  );
};

// ---- Objetos de vida da sala (ep. 12): janela com feixe de sol, relógio, tapete, estante, planta ----
const Janela: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const [w, d, h] = tam;
  const bal = Math.sin(segundos * 1.3) * 0.03;
  return (
    <group>
      <Bloco tam={[w + 0.1, h + 0.1, d]} pos={[0, h / 2, 0]} cor={PALETA.madeiraEscura} linha={0.012} />
      <mesh position={[0, h / 2, -d / 2 - 0.004]} rotation={[0, Math.PI, 0]}>
        <planeGeometry args={[w, h]} />
        <meshBasicMaterial color="#bfe3ff" toneMapped={false} />
      </mesh>
      <Bloco tam={[0.04, h, 0.04]} pos={[0, h / 2, -d / 2 - 0.01]} cor={PALETA.madeiraEscura} linha={0.006} />
      <Bloco tam={[w, 0.04, 0.04]} pos={[0, h / 2, -d / 2 - 0.01]} cor={PALETA.madeiraEscura} linha={0.006} />
      {/* cortinas que balançam */}
      {[-1, 1].map((l) => (
        <mesh key={l} position={[l * (w / 2 + 0.02) + bal * l, h / 2 + 0.05, -d / 2 - 0.05]}>
          <boxGeometry args={[0.22, h + 0.2, 0.03]} />
          <meshToonMaterial color="#d9534f" />
        </mesh>
      ))}
      {/* feixe de sol entrando pela janela (aditivo, translúcido) */}
      <mesh position={[0, h * 0.2, -1.4]} rotation={[0.55, 0, 0]}>
        <boxGeometry args={[w * 0.9, 0.01, 3.2]} />
        <meshBasicMaterial color="#fff1c2" transparent opacity={0.16} blending={THREE.AdditiveBlending} depthWrite={false} toneMapped={false} />
      </mesh>
    </group>
  );
};

const Relogio: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const r = tam[0] / 2;
  return (
    <group position={[0, tam[2] / 2, 0]}>
      <Peca geo="cilindro" args={[r, r, 0.05]} rot={[Math.PI / 2, 0, 0]} cor="#f6f0df" contorno={1.4} />
      <group position={[0, 0, -0.03]} rotation={[0, 0, -segundos * 0.5]}>
        <Peca geo="caixa" args={[0.015, r * 0.8, 0.01]} pos={[0, r * 0.4, 0]} cor="#1d1612" contorno={0} />
      </group>
      <group position={[0, 0, -0.03]} rotation={[0, 0, -segundos * 0.04]}>
        <Peca geo="caixa" args={[0.025, r * 0.55, 0.01]} pos={[0, r * 0.27, 0]} cor="#1d1612" contorno={0} />
      </group>
    </group>
  );
};

const Tapete: React.FC<ObjetoProps> = ({ tam, cor }) => {
  const [w, d, h] = tam;
  return (
    <group>
      <Bloco tam={[w, h, d]} pos={[0, h / 2, 0]} cor={cor ?? "#b5473a"} linha={0.006} />
      <Bloco tam={[w * 0.86, h * 1.4, d * 0.86]} pos={[0, h / 2, 0]} cor="#e8c27a" linha={0.004} />
      <Bloco tam={[w * 0.6, h * 1.8, d * 0.6]} pos={[0, h / 2, 0]} cor="#3f7f8a" linha={0.004} />
    </group>
  );
};

const Estante: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d, h] = tam;
  const cores = ["#c0392b", "#2e86c1", "#f1c40f", "#27ae60", "#8e44ad", "#e67e22"];
  return (
    <group>
      <Bloco tam={[w, h, d]} pos={[0, h / 2, 0]} cor={PALETA.madeiraEscura} />
      {[0.2, 0.45, 0.7, 0.92].map((f, k) => (
        <group key={k} position={[0, h * f, -d / 2 - 0.005]}>
          <Bloco tam={[w * 0.92, 0.03, d * 0.9]} pos={[0, -0.12, d / 2]} cor={PALETA.madeira} linha={0.006} />
          {Array.from({ length: 7 }).map((_, i) => (
            <Bloco key={i} tam={[0.05, 0.16 + ((i * 7 + k) % 3) * 0.03, 0.18]} pos={[-w * 0.38 + i * (w * 0.76) / 6, 0, d / 2]} cor={cores[(i + k) % cores.length]} linha={0.005} />
          ))}
        </group>
      ))}
    </group>
  );
};

const PlantaVaso: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const [w, , h] = tam;
  const bal = Math.sin(segundos * 1.1) * 0.05;
  return (
    <group>
      <Peca geo="cilindro" args={[w * 0.38, w * 0.28, h * 0.35]} pos={[0, h * 0.175, 0]} cor="#b8643a" contorno={1.2} />
      <group position={[0, h * 0.35, 0]} rotation={[0, 0, bal]}>
        {[0, 1, 2, 3, 4].map((i) => (
          <Peca key={i} geo="esfera" args={[w * 0.28]} pos={[Math.sin(i * 1.7) * w * 0.3, h * (0.2 + i * 0.11), Math.cos(i * 1.7) * w * 0.3]} esc={[1, 1.5, 0.35]} rot={[0, i * 1.3, 0.4 * Math.sin(i)]} cor={i % 2 ? "#3f9a4a" : "#2f7d3c"} contorno={0.8} />
        ))}
      </group>
    </group>
  );
};

const Mesa: React.FC<ObjetoProps> = ({ tam, cor }) => {
  const [w, d, h] = tam;
  return (
    <group>
      <Bloco tam={[w, 0.05, d]} pos={[0, h - 0.025, 0]} cor={cor ?? PALETA.madeira} />
      {[
        [-1, -1],
        [1, -1],
        [-1, 1],
        [1, 1],
      ].map(([sx, sz], i) => (
        <Bloco key={i} tam={[0.06, h - 0.05, 0.06]} pos={[(sx * (w - 0.1)) / 2, (h - 0.05) / 2, (sz * (d - 0.1)) / 2]} cor={PALETA.madeiraEscura} />
      ))}
    </group>
  );
};

const Cadeira: React.FC<ObjetoProps> = ({ tam, assento = 0.45 }) => {
  const [w, d, h] = tam;
  return (
    <group>
      <Bloco tam={[w, 0.05, d]} pos={[0, assento, 0]} cor={PALETA.madeira} />
      <Bloco tam={[w, h - assento, 0.05]} pos={[0, (assento + h) / 2, d / 2 - 0.025]} cor={PALETA.madeira} />
      {[
        [-1, -1],
        [1, -1],
        [-1, 1],
        [1, 1],
      ].map(([sx, sz], i) => (
        <Bloco key={i} tam={[0.045, assento, 0.045]} pos={[(sx * (w - 0.06)) / 2, assento / 2, (sz * (d - 0.06)) / 2]} cor={PALETA.madeiraEscura} />
      ))}
    </group>
  );
};

const Tanque: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d, h] = tam;
  return (
    <group>
      <Bloco tam={[w, h, d]} pos={[0, h / 2, 0]} cor="#c9c4b8" />
      <Bloco tam={[w * 0.8, 0.02, d * 0.7]} pos={[0, h + 0.005, 0]} cor="#7fa3b5" linha={0.01} />
      <Peca geo="cilindro" args={[0.025, 0.025, 0.35]} pos={[-w * 0.3, h + 0.17, -d * 0.4]} cor={PALETA.metal} />
      <Peca geo="cilindro" args={[0.02, 0.02, 0.18]} rot={[Math.PI / 2, 0, 0]} pos={[-w * 0.3, h + 0.33, -d * 0.32]} cor={PALETA.metal} />
    </group>
  );
};

const Casa: React.FC<ObjetoProps> = ({ tam, cor }) => {
  const [w, d, h] = tam;
  const telhado = useMemo(() => {
    const g = new THREE.BufferGeometry();
    const hw = w / 2 + 0.25, hd = d / 2 + 0.25, hr = 1.1;
    const v = new Float32Array([
      -hw, 0, -hd, hw, 0, -hd, 0, hr, -hd, -hw, 0, hd, hw, 0, hd, 0, hr, hd,
    ]);
    g.setAttribute("position", new THREE.BufferAttribute(v, 3));
    g.setIndex([0, 1, 2, 3, 5, 4, 0, 2, 5, 0, 5, 3, 1, 4, 5, 1, 5, 2]);
    g.computeVertexNormals();
    return g;
  }, [w, d]);
  const matTelha = useToon(PALETA.telha);
  return (
    <group>
      <Bloco tam={[w, h, d]} pos={[0, h / 2, 0]} cor={cor ?? PALETA.cal} linha={0.04} />
      <mesh geometry={telhado} material={matTelha} position={[0, h, 0]} castShadow />
      {/* porta e janela na fachada +X (de frente para a rua) */}
      <Bloco tam={[0.06, 2.0, 0.9]} pos={[w / 2 + 0.02, 1.0, 0]} cor="#4f6f8f" />
      <Bloco tam={[0.06, 0.8, 0.9]} pos={[w / 2 + 0.02, 1.7, d * 0.3]} cor="#f2d27a" emissivo="#f2c060" />
      <Bloco tam={[0.07, 0.9, 1.0]} pos={[w / 2 + 0.03, 1.7, d * 0.3]} cor="#6b4526" linha={0.0} />
    </group>
  );
};

const Degrau: React.FC<ObjetoProps> = ({ tam }) => <Bloco tam={[tam[0], tam[2], tam[1]]} pos={[0, tam[2] / 2, 0]} cor="#b9b0a0" />;

function texturaTexto(texto: string, larg: number, alt: number) {
  const c = document.createElement("canvas");
  const esc = 256;
  c.width = Math.round(larg * esc * 2);
  c.height = Math.round(alt * esc * 2);
  const g = c.getContext("2d")!;
  g.fillStyle = "#f4e4b0";
  g.fillRect(0, 0, c.width, c.height);
  g.strokeStyle = "#1d1612";
  g.lineWidth = c.height * 0.08;
  g.strokeRect(0, 0, c.width, c.height);
  g.fillStyle = "#1d1612";
  // a letra encolhe até caber com folga (texto de placa cortado nas bordas era erro recorrente)
  let tam = Math.round(c.height * 0.62);
  g.font = `900 ${tam}px Inter, Arial Black, sans-serif`;
  while (tam > 8 && g.measureText(texto).width > c.width * 0.84) { tam -= 2; g.font = `900 ${tam}px Inter, Arial Black, sans-serif`; }
  g.textAlign = "center";
  g.textBaseline = "middle";
  g.fillText(texto, c.width / 2, c.height * 0.54);
  const t = new THREE.CanvasTexture(c);
  t.colorSpace = THREE.SRGBColorSpace;
  return t;
}

// Placa: a face com texto aponta para dentro do cenário, no eixo mais fino.
const Placa: React.FC<ObjetoProps & { normal: [number, number] }> = ({ tam, texto = "", normal }) => {
  const [w, d, h] = tam;
  const finoX = w < d;
  const larg = finoX ? d : w;
  const tex = useMemo(() => texturaTexto(texto, larg, h), [texto, larg, h]);
  const rotY = finoX ? (normal[0] > 0 ? Math.PI / 2 : -Math.PI / 2) : normal[1] > 0 ? 0 : Math.PI;
  return (
    <group>
      <Bloco tam={[w, h, d]} pos={[0, h / 2, 0]} cor={PALETA.madeiraEscura} linha={0.015} />
      <mesh position={[finoX ? (normal[0] * w) / 2 + normal[0] * 0.002 : 0, h / 2, finoX ? 0 : (normal[1] * d) / 2 + normal[1] * 0.002]} rotation={[0, rotY, 0]}>
        <planeGeometry args={[larg * 0.92, h * 0.88]} />
        <meshBasicMaterial map={tex} toneMapped={false} />
      </mesh>
    </group>
  );
};

const Lampiao: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const [w, , h] = tam;
  const chama = 1 + 0.08 * Math.sin(segundos * 13) + 0.05 * Math.sin(segundos * 7.3);
  return (
    <group>
      <Peca geo="cilindro" args={[w * 0.45, w * 0.5, h * 0.18]} pos={[0, h * 0.09, 0]} cor={PALETA.metal} />
      <Peca geo="esfera" args={[w * 0.4]} pos={[0, h * 0.5, 0]} esc={[1, 1.3, 1]} cor="#ffcf7a" emissivo="#c97a1c" contorno={0.5} />
      <Peca geo="cone" args={[w * 0.35, h * 0.2]} pos={[0, h * 0.88, 0]} cor={PALETA.metal} />
      <pointLight position={[0, h * 0.5, 0]} intensity={2.2 * chama} distance={4.5} decay={1.8} color="#ffb85c" />
      <mesh position={[0, h * 0.5, 0]}>
        <sphereGeometry args={[w * 1.1, 16, 12]} />
        <meshBasicMaterial color="#ffc070" transparent opacity={0.07 * chama} depthWrite={false} />
      </mesh>
    </group>
  );
};

const Engradado: React.FC<ObjetoProps> = ({ id, tam }) => {
  const [w, d, h] = tam;
  const n = /trinc/.test(id) ? 1 : Math.max(1, Math.floor(w / 0.12)) * Math.max(1, Math.floor(d / 0.12));
  const cols = Math.max(1, Math.floor(w / 0.12));
  return (
    <group>
      <Bloco tam={[w, h * 0.7, d]} pos={[0, h * 0.35, 0]} cor="#5d8a6a" />
      {Array.from({ length: Math.min(n, 30) }).map((_, i) => {
        const cx = (i % cols) - (cols - 1) / 2;
        const cz = Math.floor(i / cols) - (Math.ceil(Math.min(n, 30) / cols) - 1) / 2;
        return (
          <group key={i} position={[cx * 0.12, h * 0.55, cz * 0.12]}>
            <Garrafa id={/trinc/.test(id) ? "trincada vazia" : "cheia"} tam={[0.08, 0.08, h * 0.8]} segundos={0} />
          </group>
        );
      })}
    </group>
  );
};

const Caixinhas: React.FC<{ n: number; raio: number; alt: number; semente: number }> = ({ n, raio, alt, semente }) => {
  const itens = useMemo(() => {
    let s = semente;
    const rnd = () => ((s = (s * 9301 + 49297) % 233280) / 233280);
    return Array.from({ length: n }).map(() => {
      const a = rnd() * Math.PI * 2, r = Math.sqrt(rnd()) * raio;
      const y = (1 - r / raio) * alt * rnd();
      return { p: [Math.cos(a) * r, y, Math.sin(a) * r] as [number, number, number], rot: [rnd() * 3, rnd() * 3, rnd() * 3] as [number, number, number], cor: rnd() > 0.5 ? "#f3f1ea" : "#3d7fc1" };
    });
  }, [n, raio, alt, semente]);
  return (
    <group>
      {itens.map((it, i) => (
        <Bloco key={i} tam={[0.07, 0.19, 0.07]} pos={it.p} rot={it.rot} cor={it.cor} linha={0.008} />
      ))}
    </group>
  );
};

const Lixeira: React.FC<ObjetoProps> = ({ id, tam }) => {
  const [w, , h] = tam;
  return (
    <group>
      <Peca geo="cilindro" args={[w / 2, w * 0.42, h]} pos={[0, h / 2, 0]} cor="#5b6670" />
      <group position={[0, h, 0]}>
        {/carne/.test(id) ? (
          [[-0.1, 0.05], [0.08, -0.06], [0.0, 0.1], [0.1, 0.08], [-0.08, -0.09]].map(([x, z], i) => (
            <Bloco key={i} tam={[0.16, 0.08, 0.12]} pos={[x * (w / 0.45), 0.02, z * (w / 0.45)]} rot={[0, 0.8 * i, 0]} cor={i % 2 ? "#c2543f" : "#b04a52"} linha={0.008} />
          ))
        ) : (
          <Caixinhas n={14} raio={w * 0.42} alt={0.18} semente={7} />
        )}
      </group>
    </group>
  );
};

// Pilha: centenas de caixinhas distribuídas na superfície de um monte, cada uma em tamanho real ampliado
// só o bastante para ler de longe (exagero declarado na planta).
const Pilha: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d, h] = tam;
  const itens = useMemo(() => {
    let sd = 11;
    const rnd = () => ((sd = (sd * 9301 + 49297) % 233280) / 233280);
    return Array.from({ length: 520 }).map(() => {
      const a = rnd() * Math.PI * 2, r = Math.sqrt(rnd());
      const y = Math.sqrt(Math.max(0, 1 - r * r)) * h;
      return { p: [Math.cos(a) * r * (w / 2), y, Math.sin(a) * r * (d / 2)] as [number, number, number], rot: [rnd() * 3, rnd() * 3, rnd() * 3] as [number, number, number], cor: ["#f3f1ea", "#3d7fc1", "#e0c34a", "#c84a3a"][Math.floor(rnd() * 4)] };
    });
  }, [w, d, h]);
  return (
    <group>
      <Peca geo="esfera" args={[1]} esc={[w / 2 * 0.96, h * 0.96, d / 2 * 0.96]} cor="#6f6a60" contorno={0} />
      {itens.map((it, i) => (
        <Bloco key={i} tam={[0.22, 0.55, 0.22]} pos={it.p} rot={it.rot} cor={it.cor} linha={0.02} />
      ))}
    </group>
  );
};

const Geladeira: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d, h] = tam;
  return (
    <group>
      <Bloco tam={[w, h, d]} pos={[0, h / 2, 0]} cor="#e9eef1" />
      <Bloco tam={[0.04, h * 0.25, 0.04]} pos={[w * 0.35, h * 0.7, d / 2 + 0.03]} cor={PALETA.metal} linha={0.008} />
    </group>
  );
};

const Balcao: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d, h] = tam;
  return (
    <group>
      <Bloco tam={[w, h - 0.04, d]} pos={[0, (h - 0.04) / 2, 0]} cor="#7d8fa0" />
      <Bloco tam={[w + 0.04, 0.04, d + 0.04]} pos={[0, h - 0.02, 0]} cor="#d8d4cc" />
    </group>
  );
};


// ---- Ep. 11: carne na lata x apagão ----
// Panela de ferro no fogão: carne dourada mergulhada na gordura (id com "carne") ou panela vazia.
const Panela: React.FC<ObjetoProps> = ({ id, tam, segundos }) => {
  const [w, , h] = tam;
  const r = w / 2;
  const bolha = 0.012 * Math.sin(segundos * 9);
  return (
    <group>
      <Peca geo="cilindro" args={[r, r * 0.9, h]} pos={[0, h / 2, 0]} cor="#2e2a28" />
      {[-1, 1].map((s) => (
        <Peca key={s} geo="cilindro" args={[0.025, 0.025, 0.1]} rot={[0, 0, Math.PI / 2]} pos={[s * (r + 0.04), h * 0.8, 0]} cor="#2e2a28" />
      ))}
      <Peca geo="cilindro" args={[r * 0.9, r * 0.9, 0.02]} pos={[0, h * 0.9 + bolha, 0]} cor="#e9c46a" contorno={0} />
      {/carne|frita|cheia/.test(id) &&
        [[-0.07, 0.05], [0.06, -0.03], [0.0, 0.1], [0.09, 0.08], [-0.1, -0.06]].map(([x, z], i) => (
          <Bloco key={i} tam={[0.11, 0.06, 0.09]} pos={[x * (r / 0.18), h * 0.93 + bolha, z * (r / 0.18)]} rot={[0.2 * i, 0.7 * i, 0]} cor="#b9672f" linha={0.008} />
        ))}
    </group>
  );
};

// Lata grande de carne na banha: lata de metal aberta com a carne coberta de gordura branca.
// id com "vazia" = só a lata; id com "fechada" = lata com tampa.
const Lata: React.FC<ObjetoProps> = ({ id, tam }) => {
  const [w, , h] = tam;
  const r = w / 2;
  const fechada = /fechada/.test(id);
  return (
    <group>
      <Peca geo="cilindro" args={[r, r, h]} pos={[0, h / 2, 0]} cor="#b8bcc2" />
      <Peca geo="cilindro" args={[r * 1.04, r * 1.04, 0.025]} pos={[0, h * 0.98, 0]} cor="#8e949b" />
      {fechada ? (
        <Peca geo="cilindro" args={[r * 1.02, r * 1.02, 0.04]} pos={[0, h + 0.02, 0]} cor="#a7acb3" />
      ) : (
        <>
          {/banha/.test(id) ? (
            <Peca geo="cilindro" args={[r * 0.92, r * 0.92, 0.02]} pos={[0, h * 0.96, 0]} cor="#f4efe2" contorno={0} />
          ) : (
            [[-0.08, 0.04], [0.07, -0.05], [0.02, 0.09], [-0.03, -0.08], [0.1, 0.07]].map(([x, z], i) => (
              <Bloco key={i} tam={[0.12, 0.07, 0.09]} pos={[x * (r / 0.17), h * (0.9 + 0.025 * (i % 2)), z * (r / 0.17)]} rot={[0.1 * i, 0.9 * i, 0]} cor="#b9672f" linha={0.008} />
            ))
          )}
        </>
      )}
    </group>
  );
};

const FogaoLenha: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const [w, d, h] = tam;
  const fogo = 1 + 0.12 * Math.sin(segundos * 11) + 0.06 * Math.sin(segundos * 5.3);
  return (
    <group>
      <Bloco tam={[w, h - 0.04, d]} pos={[0, (h - 0.04) / 2, 0]} cor="#c9b79a" linha={0.03} />
      <Bloco tam={[w + 0.04, 0.04, d + 0.04]} pos={[0, h - 0.02, 0]} cor="#3a3633" />
      <Bloco tam={[w * 0.4, h * 0.3, 0.04]} pos={[-w * 0.2, h * 0.3, d / 2 + 0.01]} cor="#1d1a18" />
      <Peca geo="esfera" args={[0.09 * fogo]} pos={[-w * 0.2, h * 0.28, d / 2 + 0.03]} esc={[1, 1.3, 0.5]} cor="#ffb347" emissivo="#e8761a" contorno={0} />
      <pointLight position={[-w * 0.2, h * 0.3, d / 2 + 0.3]} intensity={1.6 * fogo} distance={3.5} decay={1.8} color="#ff9a3c" />
      <Peca geo="cilindro" args={[0.07, 0.07, 1.1]} pos={[w * 0.3, h + 0.55, -d * 0.3]} cor="#3a3633" />
    </group>
  );
};

// Freezer horizontal (baú). A luzinha vermelha apaga quando a luz do episódio é a da madrugada
// (apagão); id com "apagado" força apagada.
const Freezer: React.FC<ObjetoProps> = ({ id, tam }) => {
  const [w, d, h] = tam;
  const apagado = /apagado/.test(id);
  const aberto = /aberto|poca/.test(id);
  const poca = /poca/.test(id);
  return (
    <group>
      {aberto ? (
        <>
          <Bloco tam={[w, h - 0.1, d]} pos={[0, (h - 0.1) / 2, 0]} cor="#eef1f3" />
          <Bloco tam={[w - 0.12, 0.02, d - 0.12]} pos={[0, h - 0.09, 0]} cor={poca ? "#a8d0e8" : "#cfe3ee"} linha={0} />
          {poca ? (
            <Peca geo="cilindro" args={[0.38, 0.38, 0.015]} pos={[w * 0.1, h - 0.07, 0]} cor="#b04a52" contorno={0} />
          ) : (
            [[-0.4, -0.12], [-0.12, 0.1], [0.16, -0.1], [0.4, 0.1], [-0.35, 0.14], [0.1, 0.12]].map(([x, z], i) => (
              <Bloco key={i} tam={[0.22, 0.1, 0.16]} pos={[x * (w / 1.3), h - 0.03, z * (d / 0.7)]} rot={[0, 0.2 * i, 0]} cor={i % 2 ? "#c2543f" : "#e9d5c4"} linha={0.008} />
            ))
          )}
          <group position={[0, h - 0.04, -d / 2]} rotation={[-1.9, 0, 0]}>
            <Bloco tam={[w + 0.02, 0.06, d + 0.02]} pos={[0, 0, (d + 0.02) / 2]} cor="#dfe4e8" />
          </group>
        </>
      ) : (
        <>
          <Bloco tam={[w, h - 0.06, d]} pos={[0, (h - 0.06) / 2, 0]} cor="#eef1f3" />
          <Bloco tam={[w + 0.02, 0.06, d + 0.02]} pos={[0, h - 0.03, 0]} cor="#dfe4e8" />
        </>
      )}
      <Bloco tam={[0.28, 0.05, 0.03]} pos={[w * 0.3, h * 0.55, d / 2 + 0.015]} cor="#8c949b" linha={0.006} />
      <Peca geo="esfera" args={[0.02]} pos={[-w * 0.35, h * 0.55, d / 2 + 0.02]} cor={apagado || poca ? "#4a2323" : "#ff3b30"} emissivo={apagado || poca ? undefined : "#ff1a10"} contorno={0} />
    </group>
  );
};

const Poste: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, , h] = tam;
  return (
    <group>
      <Peca geo="cilindro" args={[w * 0.5, w * 0.6, h]} pos={[0, h / 2, 0]} cor="#8b8780" />
      <Bloco tam={[1.1, 0.07, 0.07]} pos={[0, h - 0.4, 0]} cor="#6b6761" />
      <Peca geo="esfera" args={[0.1]} pos={[0.45, h - 0.55, 0]} cor="#3b3f44" contorno={0.4} />
    </group>
  );
};

// Bolo caseiro saindo do forno: massa dourada, cobertura escorrendo e fumacinha
const Bolo: React.FC<ObjetoProps> = ({ tam, segundos }) => {
  const [w, , h] = tam;
  const r = w / 2;
  return (
    <group>
      <Peca geo="cilindro" args={[r * 1.12, r * 1.12, 0.02]} pos={[0, 0.01, 0]} cor="#d9dde2" />
      <Peca geo="cilindro" args={[r, r, h * 0.8]} pos={[0, h * 0.42, 0]} cor="#d99a4e" />
      <Peca geo="cilindro" args={[r * 1.02, r * 1.02, h * 0.16]} pos={[0, h * 0.86, 0]} cor="#5a2f1d" />
      {[0, 1, 2, 3, 4, 5, 6, 7].map((i) => (
        <Peca key={i} geo="esfera" args={[r * 0.12]} esc={[1, 1.8, 1]} pos={[Math.cos(i * 0.785) * r * 0.98, h * (0.74 - (i % 3) * 0.05), Math.sin(i * 0.785) * r * 0.98]} cor="#5a2f1d" contorno={0} />
      ))}
      <Peca geo="esfera" args={[r * 0.13]} pos={[0, h * 0.98, 0]} cor="#d8323a" contorno={0.6} />
      {[0, 1, 2].map((i) => {
        const f = (segundos * 0.5 + i / 3) % 1;
        return <Peca key={"f" + i} geo="esfera" args={[r * (0.15 + f * 0.25)]} pos={[Math.sin(i * 2 + segundos) * r * 0.3, h + f * 0.35, Math.cos(i * 2) * r * 0.2]} cor="#ffffff" contorno={0} plano />;
      })}
    </group>
  );
};

// Papel dobrado (a pergunta secreta): branco, com as linhas de caneta azul
const Papel: React.FC<ObjetoProps> = ({ tam }) => {
  const [w, d] = tam;
  return (
    <group>
      <Bloco tam={[w, 0.006, d]} pos={[0, 0.003, 0]} cor="#fbf8ef" linha={0.004} />
      {[-0.25, 0, 0.25].map((k) => <Bloco key={k} tam={[w * 0.7, 0.002, d * 0.06]} pos={[0, 0.007, k * d]} cor="#3e5fb8" linha={0} />)}
    </group>
  );
};

const Generico: React.FC<ObjetoProps> = ({ tam, cor }) => <Bloco tam={[tam[0], tam[2], tam[1]]} pos={[0, tam[2] / 2, 0]} cor={cor ?? "#a89f8c"} />;

export const OBJETOS: Record<string, React.FC<any>> = {
  garrafa: Garrafa,
  carroca: Carroca,
  burro: Burro,
  mesa: Mesa,
  cadeira: Cadeira,
  banco: Cadeira,
  pia: Tanque,
  casa_terrea: Casa,
  degrau: Degrau,
  placa: Placa,
  lampiao: Lampiao,
  caixa: Engradado,
  lixeira: Lixeira,
  pilha: Pilha,
  geladeira: Geladeira,
  balcao: Balcao,
  panela: Panela,
  lata: Lata,
  fogao_lenha: FogaoLenha,
  freezer: Freezer,
  poste: Poste,
  janela: Janela,
  relogio: Relogio,
  tapete: Tapete,
  estante: Estante,
  planta: PlantaVaso,
  bolo: Bolo,
  papel: Papel,
};

export const componenteDoTipo = (tipo?: string): React.FC<any> => (tipo && OBJETOS[tipo]) || Generico;
