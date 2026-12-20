/* Release__6ApePVS -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference to the PVS and, when none are left, deletes it through
 * its virtual deleting destructor, using the safe-delete helper that skips a
 * null object and clears the pointer it was given.
 */

typedef struct ApePVSVtable {
    char pad_00[8];
    short delta;                    /* 0x08 */
    short index;                    /* 0x0A */
    void (*destroy)(void *self, int flags); /* 0x0C */
} ApePVSVtable;

typedef struct ApePVS {
    short refCount;                 /* 0x00 */
    char pad_02[0xA];
    ApePVSVtable *vtable;           /* 0x0C */
} ApePVS;

static __inline__ void SafeDelete(ApePVS **object)
{
    ApePVS *pvs = *object;

    if (pvs) {
        ApePVSVtable *vtable = pvs->vtable;

        vtable->destroy((char *)pvs + vtable->delta, 3);
        *object = 0;
    }
}

void Release__6ApePVS(ApePVS *self)
{
    if (--self->refCount <= 0)
        SafeDelete(&self);
}
