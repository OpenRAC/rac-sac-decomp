/* Remove__11ApeLightSetP16ApeLightInstance -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a light out of the set and clears its link to the set.
 */

typedef struct ApeLightSet ApeLightSet;

typedef struct ApeLightInstance {
    char pad_000[0x13C];
    ApeLightSet *owner;             /* 0x13C */
} ApeLightInstance;

typedef struct ApeTArray {
    ApeLightInstance **items;       /* 0x00 */
    unsigned short count;           /* 0x04 */
} ApeTArray;

struct ApeLightSet {
    char pad_00[0x38];
    ApeTArray instances;            /* 0x38 */
};

extern void Delete__t9ApeTArray1ZP16ApeLightInstancei(ApeTArray *self, int index);

static __inline__ unsigned int Count(const ApeTArray *self)
{
    return self->count;
}

static __inline__ ApeLightInstance **At(const ApeTArray *self, unsigned int index)
{
    return &self->items[index];
}

void Remove__11ApeLightSetP16ApeLightInstance(ApeLightSet *self, ApeLightInstance *instance)
{
    unsigned int i;

    for (i = 0; i < Count(&self->instances); i++) {
        if (*At(&self->instances, i) == instance) {
            Delete__t9ApeTArray1ZP16ApeLightInstancei(&self->instances, i);
            instance->owner = 0;
            return;
        }
    }
}
