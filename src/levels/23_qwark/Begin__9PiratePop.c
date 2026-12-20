/* Begin__9PiratePop -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the pirate's explosion effect and sets the moby's flags.
 */

struct Moby {
    unsigned char pad00[0x64];
    unsigned int flags;         /* 0x64 */
};

struct PiratePopData {
    unsigned char pad00[0xC];
    void *group;                /* 0x0C */
    struct Moby *moby;          /* 0x10 */
};

struct PiratePop {
    unsigned char pad00[0x4];
    struct PiratePopData *data; /* 0x04 */
};

extern void PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(struct Moby *moby, void *group);

void Begin__9PiratePop(struct PiratePop *self)
{
    struct Moby *moby = self->data->moby;

    PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(moby, self->data->group);
    moby->flags |= 0x28;
}
