/* Update__13IceShardsType -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down every live group of ice shards of every type; a group that runs
 * out is ended, released and moved from the active list to the free list.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, void *owner);
} VTableEntry;

typedef struct {
    VTableEntry entry[5];
} VTable;

typedef struct IceShards {
    char pad_00[8];
    const VTable *vtable;   /* 0x08 */
    char pad_0C[0x10];
    int timer;              /* 0x1C */
    void *owner;            /* 0x20 */
    char pad_24[4];
    struct IceShards *next; /* 0x28 */
} IceShards;

typedef struct {
    IceShards *active; /* 0x00 */
    IceShards *free;   /* 0x04 */
} IceShardsPool;

typedef struct IceShardsType {
    struct IceShardsType *next; /* 0x00 */
    char pad_04[8];
    IceShardsPool *pool;        /* 0x0C */
    int numActive;              /* 0x10 */
} IceShardsType;

extern IceShardsType *D_L15_0039DE20;

static __inline__ void End(IceShards *self, void *owner)
{
    const VTableEntry *end = &self->vtable->entry[4];

    end->func((char *)self + end->delta, owner);
}

static __inline__ void Release(IceShards *self, void *owner)
{
    const VTableEntry *release = &self->vtable->entry[2];

    release->func((char *)self + release->delta, owner);
}

void Update__13IceShardsType(void)
{
    IceShardsType *type;

    for (type = D_L15_0039DE20; type != 0; type = type->next) {
        IceShardsPool *pool = type->pool;
        IceShards *previous = 0;
        IceShards *shards = pool->active;
        int numActive = type->numActive;

        while (shards != 0) {
            IceShards *next = shards->next;

            if (shards->timer != 0 && --shards->timer == 0) {
                End(shards, shards->owner);
                Release(shards, shards->owner);
                shards->timer = 0;
                if (previous != 0) {
                    previous->next = next;
                } else {
                    pool->active = next;
                }
                shards->next = pool->free;
                pool->free = shards;
                numActive--;
            } else {
                previous = shards;
            }
            shards = next;
        }
        type->numActive = numActive;
    }
}
