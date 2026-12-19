// Prova de quadros: renderiza 1 quadro por segundo (ou os quadros pedidos) sem renderizar o vídeo inteiro.
// Uso: node ferramentas/prova-de-quadros.mjs ep-10 [passo=30] [escala=0.33] [saida=out/prova-ep-10]
// Depois: python3 ferramentas/folha-de-contato.py out/prova-ep-10  -> folha.jpg para revisar com visão.
import { bundle } from "@remotion/bundler";
import { renderStill, selectComposition } from "@remotion/renderer";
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
