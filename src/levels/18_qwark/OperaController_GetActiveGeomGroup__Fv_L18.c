/* OperaController_GetActiveGeomGroup__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the geometry group of the current opera verse, or -1 when no verse
 * is running.
 */

typedef struct OperaVerse {
    int geomGroup;                  /* 0x00 */
    char pad_04[0x1C];
} OperaVerse;

extern OperaVerse D_L18_0024CBE8[];
extern int OperaController_GetCurrentVerse__Fv(void);

int OperaController_GetActiveGeomGroup__Fv(void)
{
    int verse = OperaController_GetCurrentVerse__Fv();

    if (verse >= 0)
        return D_L18_0024CBE8[verse].geomGroup;
    return -1;
}
