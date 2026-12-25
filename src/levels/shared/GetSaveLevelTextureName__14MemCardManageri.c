/* GetSaveLevelTextureName__14MemCardManageri -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the file name of the picture that stands for a level in the save menu.
 * The name is tested against null before use although every branch sets one.
 */

extern const char D_FE_0011B0C8[];   /* "Location01_Museum" */
extern const char D_FE_0011B0E0[];   /* "Location02_Skyscrapers" */
extern const char D_FE_0011B0F8[];   /* "Location03_SkiResort" */
extern const char D_FE_0011B110[];   /* "Location04_RioPlanet" */
extern const char D_FE_0011B128[];   /* "Location05_Casino" */
extern const char D_FE_0011B140[];   /* "Location06_CanalWorld" */
extern const char D_FE_0011B158[];   /* "Location07_Foundry" */
extern const char D_FE_0011B170[];   /* "Location08_Graveyard" */
extern const char D_FE_0011B188[];   /* "Location09_DamPlanet" */
extern const char D_FE_0011B1A0[];   /* "Location10_UnderwaterBase" */
extern const char D_FE_0011B1C0[];   /* "Location_TreeHouse" */
extern const char D_FE_0011B1D8[];   /* "GUI/%s.bmp" */
extern const char *Make__9ApeStringPCce(const char *format, ...);

const char *GetSaveLevelTextureName__14MemCardManageri(int level)
{
    const char *name;

    switch (level) {
    case 4:
    case 5:
    case 6:
        name = D_FE_0011B0E0;
        break;
    case 7:
    case 8:
    case 9:
        name = D_FE_0011B0F8;
        break;
    case 10:
    case 11:
    case 12:
        name = D_FE_0011B110;
        break;
    case 13:
    case 14:
    case 15:
        name = D_FE_0011B128;
        break;
    case 16:
    case 17:
    case 18:
        name = D_FE_0011B140;
        break;
    case 19:
    case 20:
    case 21:
        name = D_FE_0011B158;
        break;
    case 22:
    case 23:
    case 24:
        name = D_FE_0011B170;
        break;
    case 25:
    case 26:
    case 27:
        name = D_FE_0011B188;
        break;
    case 28:
    case 29:
    case 30:
        name = D_FE_0011B1A0;
        break;
    case 31:
        name = D_FE_0011B1C0;
        break;
    case 1:
    case 2:
    case 3:
    default:
        name = D_FE_0011B0C8;
        break;
    }
    if (name == 0)
        name = D_FE_0011B0C8;
    return Make__9ApeStringPCce(D_FE_0011B1D8, name);
}
