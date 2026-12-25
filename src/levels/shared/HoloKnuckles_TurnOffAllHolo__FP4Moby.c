/* HoloKnuckles_TurnOffAllHolo__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides every hologram part of the holo-knuckles model.
 */

typedef struct Moby Moby;

extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned char group, int visible);

void HoloKnuckles_TurnOffAllHolo__FP4Moby(Moby *self)
{
    unsigned int i;

    for (i = 2; i < 7; i++) {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, i, 0);
    }
    for (i = 8; i < 10; i++) {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, i, 0);
    }
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 7, 0);
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 10, 0);
}
