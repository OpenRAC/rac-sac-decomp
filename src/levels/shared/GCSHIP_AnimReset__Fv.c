/* GCSHIP_AnimReset__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the two animation callbacks in the ship's animation sub-block and
 * resets three state words of the ship globals to their idle values.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_134BA0.c.
 */

typedef struct {
    char pad_00[0xB0];
    void *cb_B0;            /* 0xB0 */
    void *label_B4;         /* 0xB4 */
} Sub;

typedef struct {
    char pad_00[0x48];
    Sub *sub_48;            /* 0x48 */
} Obj;

extern struct GCSHIP_Globals {
    Obj *obj_00;            /* 0x00 */
    char pad_04[0x13C];
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    int f148;               /* 0x148 */
} g_gcship;

extern void GCSHIP_AnimPostAnimCallback__FP4Moby(void);
extern void GCSHIP_AnimModifyJointsCallback__FP4Moby(void);

void GCSHIP_AnimReset__Fv(void)
{
    struct GCSHIP_Globals *g = &g_gcship;
    Obj *o = g->obj_00;

    o->sub_48->cb_B0 = (void *)GCSHIP_AnimPostAnimCallback__FP4Moby;
    o->sub_48->label_B4 = (void *)GCSHIP_AnimModifyJointsCallback__FP4Moby;
    g->f148 = 0;
    g->f140 = -1;
    g->f144 = -1;
}
