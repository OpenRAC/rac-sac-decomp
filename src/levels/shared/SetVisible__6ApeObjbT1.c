/* SetVisible__6ApeObjbT1 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the visibility bit of an object's flag word and, when requested,
 * applies the same visibility to every child in its sibling chain.
 */

struct ApeObj {
    char pad_00[0xA0];
    unsigned long long flags;           /* 0xA0 */
    char pad_A8[0x50];
    struct ApeObj *sibling;             /* 0xF8 */
    struct ApeObj *first_child;         /* 0xFC */
};

void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse)
{
    struct ApeObj *child;

    self->flags = (self->flags & ~(1LL << 32)) | ((unsigned long long)(visible & 1) << 32);
    if (recurse) {
        for (child = self->first_child; child != 0; child = child->sibling)
            SetVisible__6ApeObjbT1(child, visible, recurse);
    }
}
