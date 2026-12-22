/* HEROSKIN_GetDefaultSkin__Fv -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the name of the default skin of the current hero skin group.
 */

extern int L_0F4D4C;
extern const char L_114EF0[];
extern const char L_114F00[];
extern const char L_114F48[];
extern const char L_114F50[];
extern const char L_114FA0[];
extern const char L_114FA8[];
extern const char L_114FD8[];
extern const char L_115378[];
extern void Warn__6ApeLogPCce(const char *format, ...);

const char *HEROSKIN_GetDefaultSkin__Fv(void)
{
    switch (L_0F4D4C) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return L_114EF0;
    case 2:
        return L_114F00;
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        return L_114F48;
    case 12:
        return L_114F50;
    case 18:
    case 20:
    case 21:
        return L_114FA0;
    case 19:
        return L_114FA8;
    case 22:
    case 23:
    case 24:
    case 25:
        return L_114FD8;
    default:
        Warn__6ApeLogPCce(L_115378);
        return 0;
    }
}
