/* RATCHET_GetBoltcrankingMoby__FP7RATCHET -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bolt crank moby while Ratchet is bolt cranking, otherwise null.
 */
/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03BD08.c. */
typedef struct Moby Moby;

typedef struct RATCHET {
    char pad_00[0xB58];
    Moby *boltcrankMoby;        /* 0xB58 */
} RATCHET;

extern int RATCHET_IsBoltcranking__FP7RATCHET(RATCHET *self);

Moby *RATCHET_GetBoltcrankingMoby__FP7RATCHET(RATCHET *self)
{
    if (RATCHET_IsBoltcranking__FP7RATCHET(self) != 0)
        return self->boltcrankMoby;
    return 0;
}
