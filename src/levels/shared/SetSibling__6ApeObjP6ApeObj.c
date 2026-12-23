/* SetSibling__6ApeObjP6ApeObj -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces the next sibling of an object: releases the previous one through its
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

void SetSibling__6ApeObjP6ApeObj(struct ApeObj *self, struct ApeObj *sibling)
{
    struct ApeObj *old = self->nextSibling;

    if (old != 0) {
        old->vptr->release((char *)old + old->vptr->delta);
    }
    self->nextSibling = sibling;
    if (sibling != 0) {
        sibling->refs++;
    }
}

