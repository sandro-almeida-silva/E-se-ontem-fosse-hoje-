// Tela de celular em tela cheia (inserto 2D por cima do plano de detalhe): os textos do golpe precisam ser lidos.
// Nos planos de mão em 3D a tela ficava pequena demais para ler (Sandro: impacto no texto nos momentos certos).
// Formatos de "texto":
//   "Remetente|mensagem"   balão de conversa que vai sendo digitado
//   "PIX|R$ 1.500"         tela de confirmação com o botão pulsando e o dedo tremendo em cima
//   "DIGITANDO|Nome"       conversa com os três pontinhos
//   "APPS|3"               tela inicial com os apps de banco
//   "SALVO|texto"          nota fixada com o selo de salvo
import React from "react";
import { interpolate, spring, useCurrentFrame, useVideoConfig } from "remotion";

const FONTE = "Inter, Arial, sans-serif";

export const TelaCelular: React.FC<{ texto: string; tremor?: boolean }> = ({ texto, tremor }) => {
  const f = useCurrentFrame();
  const { fps, width, height } = useVideoConfig();
  const [tipo, ...resto] = texto.split("|");
  const corpo = resto.join("|");
  const entra = spring({ frame: f, fps, config: { damping: 14, stiffness: 120 } });
  const W = width * 0.54, H = height * 0.5;
  const x0 = (width - W) / 2, y0 = height * 0.09 + (1 - entra) * height * 0.5;
  const trem = tremor ? Math.sin(f * 2.3) * 3 + Math.sin(f * 5.1) * 2 : 0;
  const u = W / 100; // unidade relativa à largura do aparelho
  const tela: React.CSSProperties = { position: "absolute", left: u * 4, top: u * 9, right: u * 4, bottom: u * 9, borderRadius: u * 5, background: "#f4f1ea", overflow: "hidden", fontFamily: FONTE };
  const barra = (nome: string, cor = "#2fa66a") => (
    <div style={{ background: cor, color: "#fff", padding: `${u * 3}px ${u * 4}px`, fontWeight: 800, fontSize: u * 6, display: "flex", alignItems: "center", gap: u * 3 }}>
      <div style={{ width: u * 9, height: u * 9, borderRadius: "50%", background: "#ffffff55" }} />
      {nome}
    </div>
  );
  let miolo: React.ReactNode = null;
  if (tipo === "PIX") {
    const pulso = 1 + Math.max(0, Math.sin(f * 0.35)) * 0.06;
    const dedoY = interpolate(f, [0, 18], [u * 40, 0], { extrapolateRight: "clamp" }) + Math.sin(f * 1.7) * u * 1.2;
    miolo = (
      <div style={tela}>
        {barra("Pix", "#1f8a8a")}
        <div style={{ textAlign: "center", marginTop: u * 8, color: "#555", fontSize: u * 5 }}>Você vai transferir</div>
        <div style={{ textAlign: "center", fontWeight: 900, fontSize: u * 14, color: "#1d1612", marginTop: u * 2 }}>{corpo}</div>
        <div style={{ textAlign: "center", color: "#c0392b", fontSize: u * 4.4, marginTop: u * 3, fontWeight: 700 }}>para: conta desconhecida</div>
        <div style={{ position: "absolute", left: u * 10, right: u * 10, bottom: u * 14, height: u * 15, borderRadius: u * 4, background: "#1f8a8a", color: "#fff", fontWeight: 900, fontSize: u * 7, display: "flex", alignItems: "center", justifyContent: "center", transform: `scale(${pulso})` }}>CONFIRMAR</div>
        <div style={{ position: "absolute", left: u * 44, bottom: u * 2 - dedoY, width: u * 15, height: u * 26, borderRadius: `${u * 8}px ${u * 8}px ${u * 3}px ${u * 3}px`, background: "#f0cfae", border: `${u * 1.1}px solid #1d1612` }} />
      </div>
    );
  } else if (tipo === "APPS") {
    miolo = (
      <div style={{ ...tela, background: "#2b3a55", display: "flex", flexWrap: "wrap", alignContent: "flex-start", gap: u * 6, padding: u * 8 }}>
        {["#8a2be2", "#e8833a", "#1f8a8a", "#555", "#555", "#555"].map((c, i) => (
          <div key={i} style={{ width: u * 18, height: u * 18, borderRadius: u * 4.5, background: c, transform: `scale(${i < 3 ? 1 + Math.max(0, Math.sin(f * 0.3 + i)) * 0.1 : 1})`, color: "#fff", fontWeight: 900, fontSize: u * 9, display: "flex", alignItems: "center", justifyContent: "center" }}>{i < 3 ? "$" : ""}</div>
        ))}
        <div style={{ width: "100%", color: "#fff", fontWeight: 900, fontSize: u * 7, textAlign: "center", marginTop: u * 6 }}>{corpo} bancos</div>
      </div>
    );
  } else if (tipo === "SALVO") {
    miolo = (
      <div style={{ ...tela, background: "#fff7c2", padding: u * 8 }}>
        <div style={{ fontWeight: 900, fontSize: u * 6.5, color: "#1d1612" }}>{corpo}</div>
        <div style={{ marginTop: u * 8, display: "inline-block", padding: `${u * 2}px ${u * 4}px`, borderRadius: u * 3, background: "#2fa66a", color: "#fff", fontWeight: 900, fontSize: u * 5, transform: `scale(${interpolate(f, [6, 14], [0, 1], { extrapolateLeft: "clamp", extrapolateRight: "clamp" })})` }}>SALVO</div>
      </div>
    );
  } else {
    const digitando = tipo === "DIGITANDO";
    const nome = digitando ? corpo : tipo;
    const enviada = corpo.startsWith(">");
    const msg = digitando ? "" : corpo.replace(/^>/, "");
    const n = Math.floor(interpolate(f, [3, 4 + msg.length * 0.6], [0, msg.length], { extrapolateLeft: "clamp", extrapolateRight: "clamp" }));
    miolo = (
      <div style={tela}>
        {barra(nome)}
        <div style={{ padding: u * 5 }}>
          {digitando ? (
            <div style={{ display: "inline-flex", gap: u * 2, background: "#fff", borderRadius: u * 5, padding: `${u * 4}px ${u * 5}px`, boxShadow: "0 2px 0 #0002" }}>
              {[0, 1, 2].map((k) => <div key={k} style={{ width: u * 4, height: u * 4, borderRadius: "50%", background: "#888", transform: `translateY(${Math.sin(f * 0.5 - k) * u * 1.5}px)` }} />)}
            </div>
          ) : (
            <div style={{ background: enviada ? "#d9fdd3" : "#fff", marginLeft: enviada ? u * 8 : 0, marginRight: enviada ? 0 : u * 8, borderRadius: u * 5, padding: `${u * 4}px ${u * 5}px`, fontSize: u * 8, fontWeight: 700, color: "#1d1612", lineHeight: 1.25, boxShadow: "0 2px 0 #0002" }}>
              {msg.slice(0, n)}
              <span style={{ opacity: f % 16 < 8 ? 1 : 0 }}>|</span>
            </div>
          )}
        </div>
      </div>
    );
  }
  return (
    <div style={{ position: "absolute", left: x0 + trem, top: y0, width: W, height: H, borderRadius: u * 10, background: "#1d1612", boxShadow: "0 18px 40px #0007", transform: `rotate(${(1 - entra) * -6 + (tremor ? Math.sin(f * 1.3) * 0.6 : 0)}deg)` }}>
      <div style={{ position: "absolute", left: "38%", right: "38%", top: u * 3.5, height: u * 2, borderRadius: u, background: "#3a3330" }} />
      {miolo}
    </div>
  );
};
