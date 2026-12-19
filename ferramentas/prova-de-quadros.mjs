// Prova de quadros: renderiza 1 quadro por segundo (ou os quadros pedidos) sem renderizar o vídeo inteiro.
// Uso: node ferramentas/prova-de-quadros.mjs ep-10 [passo=30] [escala=0.33] [saida=out/prova-ep-10]
// Depois: python3 ferramentas/folha-de-contato.py out/prova-ep-10  -> folha.jpg para revisar com visão.
import { bundle } from "@remotion/bundler";
import { renderMedia, renderStill, selectComposition } from "@remotion/renderer";
import fs from "node:fs";
import path from "node:path";

const [, , id = "ep-10", passoArg = "30", escalaArg = "0.33", saidaArg] = process.argv;
const passo = Number(passoArg), escala = Number(escalaArg);
const saida = saidaArg || `out/prova-${id}`;
fs.mkdirSync(saida, { recursive: true });
const browserExecutable = process.env.REMOTION_CHROME || undefined;
const serveUrl = await bundle({ entryPoint: path.resolve("src/index.ts"), publicDir: path.resolve("episodios") });
const comp = await selectComposition({ serveUrl, id, browserExecutable, chromiumOptions: { gl: "angle" } });
const quadros = [];
for (let f = 15; f < comp.durationInFrames; f += passo) quadros.push(f);
const t0 = Date.now();
for (const f of quadros) {
  await renderStill({ serveUrl, composition: comp, frame: f, output: `${saida}/q${String(f).padStart(5, "0")}.jpg`, imageFormat: "jpeg", jpegQuality: 85, scale: escala, browserExecutable, chromiumOptions: { gl: "angle" } });
  process.stdout.write(".");
}
console.log(`\n${quadros.length} quadros em ${((Date.now() - t0) / 1000).toFixed(0)} s -> ${saida}`);

// Trecho curto atravessando os 3 primeiros cortes: stills isolados não pegam erro de montagem/desmontagem
// de cena (foi assim que o render do ep. 10 caiu no quadro 99). Se isto falhar, o render longo também falharia.
const linha = []; let q0 = 0;
for (const c of comp.props?.planta?.cenas ?? []) { q0 += Math.round(c.duracao * comp.fps); linha.push(q0); }
for (const corte of linha.slice(0, 3)) {
  await renderMedia({ serveUrl, composition: comp, codec: "h264", outputLocation: `${saida}/corte-${corte}.mp4`, frameRange: [Math.max(0, corte - 3), Math.min(comp.durationInFrames - 1, corte + 3)], concurrency: 1, browserExecutable, chromiumOptions: { gl: "angle" }, muted: true });
}
console.log(`cortes ${linha.slice(0, 3).join(", ")} atravessados sem erro`);
