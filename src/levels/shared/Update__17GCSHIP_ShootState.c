/* Update__17GCSHIP_ShootState -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Depending on the global shoot mode, blends the ship into or out of the
 * shooting animation; returns 0 when there is no mode and -1 otherwise.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_137800.c.
 */

typedef struct GCSHIP_ShootState GCSHIP_ShootState;

extern int D_L24_003A5D5C;
extern int GCSHIP_AnimGetActive__Fv(void);
extern void GCSHIP_AnimBlendActive__F10GCS_AnimIDff(int id, float a, float b);

int Update__17GCSHIP_ShootState(GCSHIP_ShootState *self)
{
    int mode = D_L24_003A5D5C;

    if (mode == -1) {
        return 0;
    }
    if (mode == 1) {
        int shooting = GCSHIP_AnimGetActive__Fv() == 3;

        if (!shooting) {
            GCSHIP_AnimBlendActive__F10GCS_AnimIDff(3, 0.0f, 0.15f);
        }
    } else {
        if (GCSHIP_AnimGetActive__Fv() == 3) {
            GCSHIP_AnimBlendActive__F10GCS_AnimIDff(2, 0.0f, 0.15f);
        }
    }
    return -1;
}
