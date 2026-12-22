/* HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the path of the character files of a hero skin. Returns 0 for a skin that does
 * not exist.
 */

extern const char L_1151C0[];
extern const char L_1151D8[];
extern const char L_1151F8[];
extern const char L_115210[];
extern const char L_115228[];
extern const char L_115238[];
extern const char L_115250[];
extern const char L_115260[];
extern const char L_115278[];
extern const char L_115288[];
extern const char L_1152A0[];
extern const char L_1152B8[];
extern const char L_1152C8[];
extern const char L_1152D8[];
extern const char L_1152E8[];
extern const char L_1152F8[];
extern const char L_115310[];
extern const char L_115328[];
extern const char L_115378[];
extern const char L_115390[];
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
        name = L_1151C0;
        break;
    case 7:
        name = L_1151D8;
        break;
    case 8:
        name = L_1151F8;
        break;
    case 9:
        name = L_115210;
        break;
    case 10:
        name = L_115228;
        break;
    case 2:
        name = L_115238;
        break;
    case 11:
        name = L_115250;
        break;
    case 14:
        name = L_115260;
        break;
    case 15:
        name = L_115278;
        break;
    case 16:
        name = L_115288;
        break;
    case 12:
        name = L_1152A0;
        break;
    case 13:
        name = L_1152B8;
        break;
    case 17:
        name = L_1152C8;
        break;
    case 18:
        name = L_1152D8;
        break;
    case 20:
        name = L_1152E8;
        break;
    case 21:
        name = L_1152F8;
        break;
    case 19:
        name = L_115310;
        break;
    case 22:
    case 23:
    case 24:
    case 25:
        name = L_115328;
        break;
    default:
        Warn__6ApeLogPCce(L_115378);
        *out = 0;
        return 0;
    }
    Snprintf__9ApeStringPciPCce(out, 64, L_115390, name);
    return out;
}
