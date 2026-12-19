// Registro de episódios: cada episódio tem sua pasta em episodios/ep-NN com planta.json e episodio.json.
// Episódio novo = uma pasta nova + uma linha aqui.
import type { Episodio, Planta } from "./nucleo/planta";
import planta10 from "../episodios/ep-10/planta.json";
import ep10 from "../episodios/ep-10/episodio.json";

export const EPISODIOS: { id: string; pasta: string; planta: Planta; ep: Episodio }[] = [
  { id: "ep-10", pasta: "ep-10", planta: planta10 as unknown as Planta, ep: ep10 as unknown as Episodio },
];
