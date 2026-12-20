/* CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_15F910.c.
 *
 * When the crate teleporter can go, stores the spawn type, the callback and
 * the other moby in the teleporter's sub-record, sets the state to 1 and
 * returns 1; otherwise returns 0.
 */

struct Moby;

extern int CrateTeleporter_CanGo__FP4Moby(struct Moby *self);
extern void CTP_SetState__FP4MobyUc(struct Moby *self, unsigned char state);

int CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(struct Moby *self, int spawnType,
    void *callback, struct Moby *other)
{
    char *v;

    if (CrateTeleporter_CanGo__FP4Moby(self)) {
        v = *(char **)((char *)self + 0x58);
        *(int *)(v + 0x4) = spawnType;
        *(void **)(v + 0x8) = callback;
        *(struct Moby **)(v + 0xC) = other;
        CTP_SetState__FP4MobyUc(self, 1);
        return 1;
    }
    return 0;
}
