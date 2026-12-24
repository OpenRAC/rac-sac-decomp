/* Lvl04Gondola_SetupMeshGroup__FP4Mobyb -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides every mesh group of a gondola, then shows either the two groups of the
 * special gondola or one of two variants for each of its four parts.
 */

struct Moby;

extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(struct Moby *moby, unsigned char group, int enabled);
extern int rand(void);

/* Picks one of `count` consecutive mesh groups. */
static __inline__ int PickGroup(int first, int count)
{
    return rand() % count + first;
}

void Lvl04Gondola_SetupMeshGroup__FP4Mobyb(struct Moby *self, int special)
{
    unsigned int group;

    for (group = 1; group < 15; group++)
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, group, 0);

    if (special) {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 13, 1);
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 14, 1);
    } else {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, PickGroup(1, 2), 1);
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, PickGroup(4, 2), 1);
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, PickGroup(7, 2), 1);
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, PickGroup(10, 2), 1);
    }
}
