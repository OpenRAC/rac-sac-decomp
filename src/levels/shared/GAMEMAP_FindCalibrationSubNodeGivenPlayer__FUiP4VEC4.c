/* GAMEMAP_FindCalibrationSubNodeGivenPlayer__FUiP4VEC4 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the map gates for the given index, then returns the first of the three
 * calibration zones of that index that contains the player's X/Z position.
 * Returns 0 when a gate fails, a zone pointer is missing, or no zone matches.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A7BB8.c.
 */

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Zone {
    char pad_00[0x14];              /* 0x00 */
    float x0;                       /* 0x14 */
    float z0;                       /* 0x18 */
    float x1;                       /* 0x1C */
    float z1;                       /* 0x20 */
} Zone;

typedef struct Row {
    Zone *z[3];                     /* 0x00 */
} Row;

extern Row D_FE_000FC670[];
extern int GAMEMAP_HacksSayShowMap__FUi(unsigned int idx);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int idx);

int GAMEMAP_FindCalibrationSubNodeGivenPlayer__FUiP4VEC4(unsigned int idx, VEC4 *pos)
{
    unsigned int i;
    Zone *z;

    if (!GAMEMAP_HacksSayShowMap__FUi(idx))
        return 0;
    if (!GAMEMAP_ThisLevelHasMaps__FUi(idx))
        return 0;
    for (i = 0; i < 3; i++) {
        z = D_FE_000FC670[idx].z[i];
        if (!z)
            return 0;
        if (pos->x >= z->x0 && pos->x <= z->x1 && pos->z >= z->z0 && pos->z <= z->z1)
            return i;
    }
    return 0;
}
