// "A Guerra da Lagosta" em 3D, no tempo da voz. 16x9. Um arquivo por capitulo.
#include "lugares.h"
#include "cap01.h"
#include "cap02.h"
#include "cap03.h"
#include "cap04.h"
#include "cap05.h"
#include "cap06.h"
#include "cap07.h"
namespace m3 {
vector<Cena> cenas() { return {
    {0, a01, VULTO, 1, 0}, {13, a02, CORTE}, {20, a03, CHICOTE, -1, 0}, {28, a04, FOCO}, {41, a05, FUSAO}, {53, a06, ESCURO},
    {62, b01, FUSAO}, {69, b02, VULTO, 1, 0}, {77, b03, CORTE}, {81, b04, CORTE}, {92, b05, CORTE}, {98, b06, CHICOTE, -1, 0}, {105, b07, ESCURO}, {113, b08, CORTE}, {117, b09, CLARAO}, {123, b10, FUSAO},
    {129, b11, VULTO, -1, 0}, {138, b12, CORTE}, {151, b13, CHICOTE, 1, 0}, {154, b14, FOCO}, {158, b15, CORTE},
    {164, c01, FUSAO}, {174, c02, CORTE}, {182, c03, FOCO}, {192, c04, VULTO, 1, 0}, {200, c05, FUSAO}, {210, c06, CORTE}, {215, c07, CORTE}, {225, c08, CLARAO},
    {227, d01, FUSAO}, {240, d02, CORTE}, {248, d03, VULTO, -1, 0}, {255, d04, CORTE}, {257, d05, CLARAO}, {263, d06, CORTE}, {271, d07, CHICOTE, 1, 0}, {279, d08, CLARAO}, {286, d09, ESCURO}, {290, d10, CORTE}, {297, d11, FUSAO}, {305, d12, CORTE}, {312, d13, CHICOTE, -1, 0}, {319, d14, CORTE}, {323, d15, CORTE},
    {326, e01, ESCURO}, {334, e02, CORTE}, {338, e03, CORTE}, {346, e04, FUSAO}, {354, e05, CHICOTE, 1, 0}, {363, e06, CORTE}, {369, e07, FUSAO}, {374, e08, CORTE}, {379, e09, CORTE}, {382, e10, CHICOTE, -1, 0}, {389, e11, CORTE}, {393, e12, ESCURO}, {401, e13, FUSAO}, {406, e14, CORTE}, {408, e15, CORTE}, {413, e16, CORTE}, {416, e17, FUSAO},
    {422, f01, FUSAO}, {433, f02, ESCURO}, {442, f03, CHICOTE, 1, 0}, {446, f04, CORTE}, {454, f05, CORTE}, {462, f06, VULTO, 1, 0}, {467, f07, CORTE}, {476, f08, CORTE}, {483, f09, CLARAO}, {488, f10, FUSAO}, {496, f11, CORTE}, {505, f12, CORTE}, {512, f13, FUSAO},
    {524, g01, CLARAO}, {534, g02, CORTE}, {539, g03, VULTO, -1, 0}, {544, g04, CORTE}, {553, g05, CLARAO} }; }
}
#include "montagem3d.h"
