import { Config } from "@remotion/cli/config";

// Concorrência 1: concorrência alta já gerou quadros piscando da metade da tela para baixo (ep. 1).
Config.setConcurrency(1);
Config.setVideoImageFormat("jpeg");
Config.setJpegQuality(92);
Config.setChromiumOpenGlRenderer("angle");
Config.setPublicDir("episodios");
if (process.env.REMOTION_CHROME) Config.setBrowserExecutable(process.env.REMOTION_CHROME);
