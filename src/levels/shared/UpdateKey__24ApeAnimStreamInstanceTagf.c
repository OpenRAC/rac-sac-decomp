/* UpdateKey__24ApeAnimStreamInstanceTagf -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the owning stream's update hook for this tag and stores its result
 * back into the tag's key word.
 */

struct ApeAnimStreamInstanceTag;

/* Vtable slice: 0x10 = short this-adjustment, 0x14 = update hook. */
struct AnimStreamVtable {
    unsigned char pad_00[0x10];
    short adjust;
    unsigned char pad_12[0x2];
    unsigned int (*update)(void *self, unsigned int key, unsigned int a, unsigned int b);
};

/* Owner object: 0x14 = vtable pointer. */
struct AnimStreamOwner {
    unsigned char pad_00[0x14];
    const struct AnimStreamVtable *vtable;
};

/* struct ApeAnimStreamInstanceTag: 0x04 = key, 0x10/0x14 = inputs, 0x18 = owner. */
struct ApeAnimStreamInstanceTag {
    unsigned char pad_00[0x4];
    unsigned int key;
    unsigned char pad_08[0x8];
    unsigned int input10;
    unsigned int input14;
    struct AnimStreamOwner *owner;
};

void UpdateKey__24ApeAnimStreamInstanceTagf(struct ApeAnimStreamInstanceTag *self, float t)
{
    struct AnimStreamOwner *owner = self->owner;
    const struct AnimStreamVtable *vtable = owner->vtable;

    self->key = vtable->update((unsigned char *)owner + vtable->adjust, self->key, self->input10, self->input14);
}
