/* TreeHouse_lightningDisk_draw__FPC8MobyType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the type's table of 0x80-byte mobys and forwards every
 * record whose low flag bit is set to the animation callback manager.
 */

struct EffectCallbackManager;

struct Moby {
    char pad_00[0x58];
    struct EffectCallbackManager *effects;  /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
};

struct MobyType {
    char pad_00[0xC];
    struct Moby *records;               /* 0xC */
    char pad_10[0x2C];
    int record_count;                       /* 0x3C */
};

extern void PostAnimCallback__21EffectCallbackManagerP4Moby(
    struct EffectCallbackManager *self, struct Moby *object);

void TreeHouse_lightningDisk_draw__FPC8MobyType(const struct MobyType *self)
{
    struct Moby *rec;

    for (rec = self->records; rec != self->records + self->record_count; rec++) {
        if (rec->flags & 1)
            PostAnimCallback__21EffectCallbackManagerP4Moby(rec->effects, rec);
    }
}
