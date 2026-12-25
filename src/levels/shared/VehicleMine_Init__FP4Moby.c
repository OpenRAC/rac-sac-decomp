/* VehicleMine_Init__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a new mine: in level 8 it shows the mesh group that fits the state of gadget
 * 12, elsewhere it only colours the mine.
 */

typedef struct Moby {
    char pad_00[0x6C];
    unsigned int color;             /* 0x6C */
} Moby;

extern int G_levelId;
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);

int VehicleMine_Init__FP4Moby(Moby *self)
{
    if (G_levelId == 8) {
        MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
        if (GADGET_IsTransformed__FUi(12)) {
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 0, 0);
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 1);
        } else {
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 0, 1);
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 0);
        }
    } else {
        self->color = 0xFF0000FF;
    }
    return 1;
}
