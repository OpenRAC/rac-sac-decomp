/* SetMirror__6ApeObjbT1 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the mirror bit in the object's flag word and, when requested,
 * applies the same setting to each child object in its sibling chain.
 */

struct ApeObj {
    unsigned char pad_00[0xA0];
    unsigned long flags;          /* 0xA0 */
    unsigned char pad_A8[0x50];
    struct ApeObj *nextSibling;   /* 0xF8 */
    struct ApeObj *firstChild;    /* 0xFC */
};

void SetMirror__6ApeObjbT1(struct ApeObj *self, int mirror, int recursive)
{
    struct ApeObj *child;

    self->flags = (self->flags & ~(1L << 33)) | ((unsigned long)(mirror & 1) << 33);
    if (recursive) {
        child = self->firstChild;
        if (child != 0) {
            do {
                SetMirror__6ApeObjbT1(child, mirror, 1);
                child = child->nextSibling;
            } while (child != 0);
        }
    }
}
