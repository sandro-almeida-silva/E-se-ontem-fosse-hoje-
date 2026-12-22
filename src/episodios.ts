// Registro de episódios: cada episódio tem sua pasta em episodios/ep-NN com planta.json e episodio.json.
// Episódio novo = uma pasta nova + uma linha aqui.
import type { Episodio, Planta } from "./nucleo/planta";
import planta10 from "../episodios/ep-10/planta.json";
import ep10 from "../episodios/ep-10/episodio.json";
import planta11 from "../episodios/ep-11/planta.json";
import ep11 from "../episodios/ep-11/episodio.json";
import planta12 from "../episodios/ep-12/planta.json";
import ep12 from "../episodios/ep-12/episodio.json";
import plantaEl from "../episodios/ep-12-elenco/planta.json";
import epEl from "../episodios/ep-12-elenco/episodio.json";

export const EPISODIOS: { id: string; pasta: string; planta: Planta; ep: Episodio }[] = [
  { id: "ep-10", pasta: "ep-10", planta: planta10 as unknown as Planta, ep: ep10 as unknown as Episodio },
  { id: "ep-11", pasta: "ep-11", planta: planta11 as unknown as Planta, ep: ep11 as unknown as Episodio },
  { id: "ep-12", pasta: "ep-12", planta: planta12 as unknown as Planta, ep: ep12 as unknown as Episodio },
  { id: "ep-12-elenco", pasta: "ep-12-elenco", planta: plantaEl as unknown as Planta, ep: epEl as unknown as Episodio },
];
