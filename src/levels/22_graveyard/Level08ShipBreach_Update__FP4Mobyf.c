/* Level08ShipBreach_Update__FP4Mobyf -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the ship breach up once the moby it is linked to is no longer active.
 */

typedef struct Moby {
    char pad_00[0x54];
    struct Moby **params;       /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;         /* 0x64 */
} Moby;

extern void Level08ShipBreach_Explode__FP4Moby(Moby *self);

void Level08ShipBreach_Update__FP4Mobyf(Moby *self, float dt)
{
    Moby *linked = *self->params;

    if (!(linked->flags & 1)) {
        Level08ShipBreach_Explode__FP4Moby(self);
    }
}
