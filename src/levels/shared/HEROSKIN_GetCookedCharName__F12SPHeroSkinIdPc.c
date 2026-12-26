/* HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the path of the character files of a hero skin. Returns 0 for a skin that does
 * not exist.
 */

extern const char D_FE_001151C0[];
extern const char D_FE_001151D8[];
extern const char D_FE_001151F8[];
extern const char D_FE_00115210[];
extern const char D_FE_00115228[];
extern const char D_FE_00115238[];
extern const char D_FE_00115250[];
extern const char D_FE_00115260[];
extern const char D_FE_00115278[];
extern const char D_FE_00115288[];
extern const char D_FE_001152A0[];
extern const char D_FE_001152B8[];
extern const char D_FE_001152C8[];
extern const char D_FE_001152D8[];
extern const char D_FE_001152E8[];
extern const char D_FE_001152F8[];
extern const char D_FE_00115310[];
extern const char D_FE_00115328[];
extern const char D_FE_00115378[];
extern const char D_FE_00115390[];
extern void Warn__6ApeLogPCce(const char *format, ...);
extern int Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);

char *HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(int skin, char *out)
{
    const char *name;

    switch (skin) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        name = D_FE_001151C0;
        break;
    case 7:
        name = D_FE_001151D8;
        break;
    case 8:
        name = D_FE_001151F8;
        break;
    case 9:
        name = D_FE_00115210;
        break;
    case 10:
        name = D_FE_00115228;
        break;
    case 2:
        name = D_FE_00115238;
        break;
    case 11:
        name = D_FE_00115250;
        break;
    case 14:
        name = D_FE_00115260;
        break;
    case 15:
        name = D_FE_00115278;
        break;
    case 16:
        name = D_FE_00115288;
        break;
    case 12:
        name = D_FE_001152A0;
        break;
    case 13:
        name = D_FE_001152B8;
        break;
    case 17:
        name = D_FE_001152C8;
        break;
    case 18:
        name = D_FE_001152D8;
        break;
    case 20:
        name = D_FE_001152E8;
        break;
    case 21:
        name = D_FE_001152F8;
        break;
    case 19:
        name = D_FE_00115310;
        break;
    case 22:
    case 23:
    case 24:
    case 25:
        name = D_FE_00115328;
        break;
    default:
        Warn__6ApeLogPCce(D_FE_00115378);
        *out = 0;
        return 0;
    }
    Snprintf__9ApeStringPciPCce(out, 64, D_FE_00115390, name);
    return out;
}
