/* GCSHIP_AnimIsLooping__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the active ship animation loops. Returns 0 when no
 * animation is active.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_134868.c.
 */
typedef struct {
    char pad_00[0x48];
    char *f_48;
    char pad_4C[0x64 - 0x4C];
    unsigned int f_64;
} GcsShipState;

extern GcsShipState *g_gcship;
extern int GCSHIP_AnimGetActive__Fv(void);
extern int ANIM_IsLooping__FP13ANIM_Instance(char *anim);

int GCSHIP_AnimIsLooping__Fv(void)
{
    GcsShipState *c;
    unsigned int flag;

    if (GCSHIP_AnimGetActive__Fv() == -1) {
        return 0;
    }
    c = g_gcship;
    flag = (c->f_64 >> 3) & 0x20;
    return ANIM_IsLooping__FP13ANIM_Instance(c->f_48 + 0x48 + flag);
}
