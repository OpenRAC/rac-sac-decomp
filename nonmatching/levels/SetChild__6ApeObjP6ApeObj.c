/* SetChild__6ApeObjP6ApeObj -- 96 bytes. FE.REL 0x0B5FB0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 8 of 24 words differ.
 * Retail copies the second argument into a saved register before the
 * return-address save and loads the old link into an argument register; the
 * attempt schedules the copy later and uses a different register for the
 * old link. Register allocation and scheduling.
 *
 * Replaces an object's first child link: notifies the previous child
 * through its virtual handler, stores the new child, and increments the new
 * child's reference count if non-null.
 *
 * Reopen with the new child copied into a local at the top of the function,
 * before the old link is read, since retail's early copy suggests the
 * argument is live from the start, and compare with the sibling link setter
 * at the neighbouring offset.
 */
struct ApeObj;

struct ApeObjVtbl {
    char pad_00[0x10];
    short delta;                                       /* 0x10 */
    void (*handler)(void *self, struct ApeObj *child); /* 0x14 */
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
        old->vptr->handler((char *)old + old->vptr->delta, old);
    }
    self->firstChild = child;
    if (child != 0) {
        child->refs++;
    }
}
