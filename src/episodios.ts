// Registro de episódios: cada episódio tem sua pasta em episodios/ep-NN com planta.json e episodio.json.
// Episódio novo = uma pasta nova + uma linha aqui.
import type { Episodio, Planta } from "./nucleo/planta";

export const EPISODIOS: { id: string; pasta: string; planta: Planta; ep: Episodio }[] = [];
