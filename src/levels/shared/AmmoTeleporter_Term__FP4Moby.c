/* AmmoTeleporter_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends and removes every effect callback the teleporter still holds.
 */

struct Moby;
struct EffectCallback;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, struct Moby *moby); /* 0x04 */
} VirtualEntry;

typedef struct EffectCallbackTable {
    VirtualEntry unk_00[2];         /* 0x00 */
    VirtualEntry remove;            /* 0x10 */
    VirtualEntry unk_18;            /* 0x18 */
    short endDelta;                 /* 0x20 */
    short endIndex;                 /* 0x22 */
    int (*end)(void *self, struct Moby *moby); /* 0x24 */
} EffectCallbackTable;

typedef struct EffectCallback {
    char pad_00[8];
    const EffectCallbackTable *table; /* 0x08 */
} EffectCallback;

typedef struct EffectCallbackManager {
    EffectCallback *first;          /* 0x00 */
} EffectCallbackManager;

typedef struct Moby {
    char pad_00[0x58];
    EffectCallbackManager *effects; /* 0x58 */
} Moby;

void AmmoTeleporter_Term__FP4Moby(Moby *self)
{
    EffectCallbackManager *effects = self->effects;

    while (effects->first != 0) {
        EffectCallback *callback = effects->first;

        callback->table->end((char *)callback + callback->table->endDelta, self);
        callback->table->remove.call((char *)callback + callback->table->remove.delta, self);
    }
}
