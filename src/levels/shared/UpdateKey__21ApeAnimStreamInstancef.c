/* UpdateKey__21ApeAnimStreamInstancef -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the key index through the owner's accessor, then passes it with
 * the time to the instance's update method, stores the result as the current
 * key and marks the owner as updated when the instance is set.
 */

typedef struct AnimStreamOwnerTable {
    char pad_00[0x20];
    short delta;                    /* 0x20 */
    char pad_22[2];
    int (*getIndex)(void *self);    /* 0x24 */
} AnimStreamOwnerTable;

typedef struct AnimStreamOwner {
    char pad_00[0xC];
    unsigned char updated;          /* 0xC */
    char pad_0D[0x2C - 0xD];
    AnimStreamOwnerTable *table;    /* 0x2C */
} AnimStreamOwner;

typedef struct AnimStreamInstance {
    char pad_00[0x18];
    int (*update)(void *self, int key, int index, float time);   /* 0x18 */
} AnimStreamInstance;

typedef struct ApeAnimStreamInstance {
    AnimStreamOwner *owner;         /* 0x0 */
    int key;                        /* 0x4 */
    AnimStreamInstance *instance;   /* 0x8 */
} ApeAnimStreamInstance;

void UpdateKey__21ApeAnimStreamInstancef(ApeAnimStreamInstance *self, float time)
{
    int index;

    if (self->instance) {
        index = self->owner->table->getIndex((char *)self->owner + self->owner->table->delta);
        self->key = self->instance->update(self->instance, self->key, index, time);
        self->owner->updated = 1;
    }
}
