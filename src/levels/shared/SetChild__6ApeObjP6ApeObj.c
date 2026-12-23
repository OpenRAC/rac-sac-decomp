/* SetChild__6ApeObjP6ApeObj -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces the first child of an object: releases the previous child through its
 * virtual method, stores the new one and takes a reference to it.
 */

struct ApeObj;

struct ApeObjVtbl {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    void (*release)(void *self);    /* 0x14 */
};

struct ApeObj {
    unsigned short refs;                               /* 0x00 */
    char pad_02[0xA];
    struct ApeObjVtbl *vptr;                           /* 0x0C */
    char pad_10[0xF8 - 0x10];
    struct ApeObj *nextSibling;                        /* 0xF8 */
    struct ApeObj *firstChild;                         /* 0xFC */
};

void SetChild__6ApeObjP6ApeObj(struct ApeObj *self, struct ApeObj *child)
{
    struct ApeObj *old = self->firstChild;

    if (old != 0) {
        old->vptr->release((char *)old + old->vptr->delta);
    }
    self->firstChild = child;
    if (child != 0) {
        child->refs++;
    }
}

