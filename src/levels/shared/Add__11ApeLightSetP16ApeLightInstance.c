/* Add__11ApeLightSetP16ApeLightInstance -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a light instance to the set's array and records the set as the
 * instance's owner.
 */

struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct ApeLightSet;

struct ApeLightInstance {
    char pad_00[0x13C];
    struct ApeLightSet *owner;      /* 0x13C */
};

struct ApeLightSet {
    char pad_00[0x38];
    struct ApeArray instances;      /* 0x38 */
};

extern int Append__t9ApeTArray1ZP16ApeLightInstanceRCP16ApeLightInstance(struct ApeArray *self,
    struct ApeLightInstance **value);

void Add__11ApeLightSetP16ApeLightInstance(struct ApeLightSet *self, struct ApeLightInstance *instance)
{
    Append__t9ApeTArray1ZP16ApeLightInstanceRCP16ApeLightInstance(&self->instances, &instance);
    instance->owner = self;
}
