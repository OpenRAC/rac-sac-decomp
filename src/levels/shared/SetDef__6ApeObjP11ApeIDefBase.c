/* SetDef__6ApeObjP11ApeIDefBase -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the object's current definition, stores the new one with a
 * reference count increment, and marks the object dirty.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_t10ApeTRefPtr1Z10AglTexture.c
 * (release-through-vtable shape).
 */

struct ApeObj;

struct ObjectVtable {
    unsigned char prefix[0x10];
    short adjustment;
    void (*release)(void *object);
};

struct ApeIDefBase {
    unsigned short refcount;                    /* 0x00 */
    unsigned char pad_02[0xA];
    const struct ObjectVtable *vtable;          /* 0x0C */
};

struct ApeObj {
    unsigned char pad_00[0xCC];
    struct ApeIDefBase *def;                    /* 0xCC */
};

extern void Dirty__6ApeObj(struct ApeObj *self);

void SetDef__6ApeObjP11ApeIDefBase(struct ApeObj *self, struct ApeIDefBase *def)
{
    struct ApeIDefBase *old = self->def;

    if (old) {
        const struct ObjectVtable *vtable = old->vtable;
        vtable->release((unsigned char *)old + vtable->adjustment);
    }
    self->def = def;
    if (def) {
        def->refcount++;
        Dirty__6ApeObj(self);
    }
}
