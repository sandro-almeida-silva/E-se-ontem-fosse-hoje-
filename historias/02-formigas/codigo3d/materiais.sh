#!/bin/bash
# Baixa os materiais fotografados e os modelos escaneados (Poly Haven, dominio publico CC0) e prepara para o C++.
# Uso: sudo apt install libembree-dev; MATERIAIS=/pasta ./materiais.sh   (uns 2,5 GB; precisa de git, curl, python3 com numpy e pillow)
set -e; X=${MATERIAIS:-${TRABALHO:-/tmp/formigas3d}/tx}; A=$(cd "$(dirname "$0")"; pwd); mkdir -p $X/n $X/src/hdr; cd $X
V=oidn-2.3.3.x86_64.linux; [ -d $V ] || curl -sL https://github.com/RenderKit/oidn/releases/download/v2.3.3/$V.tar.gz | tar xz
G=https://github.com/zuujis-cc0
clona() { [ -d n/$1 ] || git clone -q --filter=blob:none --no-checkout --depth 1 $G/$1 n/$1; }
while read nome rep; do clona $rep; L=$(git -C n/$rep ls-tree -r --name-only HEAD "$nome/1k/" | grep -vE '\.(blend|usd|fbx|exr)$|mtlx'); if echo "$L" | grep -q _rough; then L=$(echo "$L" | grep -vE '_(nor_dx|ao|disp|spec|metal|rough_ao|arm|bump)_'); else L=$(echo "$L" | grep -vE '_(nor_dx|ao|disp|spec|metal|bump)_'); fi
  for p in $L; do [ -s src/$p ] || { mkdir -p src/$(dirname $p); git -C n/$rep show HEAD:$p > src/$p; }; done; echo $nome; done <<'FIM'
antique_ceramic_vase_01 polyhaven-models-decor-and-art
book_encyclopedia_set_01 polyhaven-models-office-and-stationery
brass_candleholders polyhaven-models-lighting
ceramic_vase_01 polyhaven-models-decor-and-art
ceramic_vase_02 polyhaven-models-decor-and-art
ceramic_vase_03 polyhaven-models-decor-and-art
clay_roof_tiles_02 polyhaven-textures-ceramic
cobblestone_floor_08 polyhaven-textures-stone
dandelion_01 polyhaven-models-nature
dark_wood polyhaven-textures-wood
dirty_concrete polyhaven-textures-concrete-2
excavated_soil_wall polyhaven-textures-ground-and-terrain-2
fern_02 polyhaven-models-nature
flour polyhaven-textures-organic
grass_medium_01 polyhaven-models-nature-2
grass_medium_02 polyhaven-models-nature-2
hessian_230 polyhaven-textures-textiles-and-leather-2
island_tree_01 polyhaven-models-nature-2
island_tree_02 polyhaven-models-nature-2
jug_01 polyhaven-models-food-and-kitchen
large_grey_tiles polyhaven-textures-stone-2
large_sandstone_blocks_01 polyhaven-textures-brick-and-block-3
leafy_grass polyhaven-textures-ground-and-terrain-3
namaqualand_stones_01 polyhaven-models-nature-3
oak_veneer_01 polyhaven-textures-wood-2
old_planks_02 polyhaven-textures-wood-2
painted_plaster_wall polyhaven-textures-concrete-2
palm_tree_bark polyhaven-textures-wood-3
plastered_wall_04 polyhaven-textures-concrete-3
potted_plant_01 polyhaven-models-nature-5
potted_plant_02 polyhaven-models-nature-5
red_laterite_soil_stones polyhaven-textures-ground-and-terrain-4
rough_linen polyhaven-textures-textiles-and-leather-2
ship_pinnace polyhaven-models-vehicles-and-transport
terracotta_floor_tiles polyhaven-textures-ceramic
velour_velvet polyhaven-textures-textiles-and-leather-2
weed_plant_02 polyhaven-models-nature-5
wicker_basket_01 polyhaven-models-containers-and-storage
wine_barrel_01 polyhaven-models-containers-and-storage
wooden_crate_01 polyhaven-models-containers-and-storage
worn_brick_floor polyhaven-textures-brick-and-block-4
worn_plaster_wall polyhaven-textures-concrete-4
FIM
C=kloofendal_48d_partly_cloudy_puresky; clona polyhaven-hdris-pure-skies; [ -s src/hdr/$C.hdr ] || git -C n/polyhaven-hdris-pure-skies show HEAD:$C/${C}_2k.hdr > src/hdr/$C.hdr
python3 -I $A/converter_materiais.py
