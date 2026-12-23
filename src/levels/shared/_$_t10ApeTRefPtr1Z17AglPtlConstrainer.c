/* _$_t10ApeTRefPtr1Z17AglPtlConstrainer -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the retained object held by the pointer: drops its count, runs the
 * destructor through the object's vtable when the count reaches zero, and frees
 * the pointer itself when the deleting flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_t10ApeTRefPtr1Z11AglIPtlInit.c.
 */

struct RefVtable {
    unsigned char prefix[8];
    short destructorAdjustment;         /* 0x08 */
    void (*destructor)(void *self, int flags);  /* 0x0C */
};

struct RefObject {
    short count;                        /* 0x00 */
    const struct RefVtable *vtable;     /* 0x04 */
};

typedef struct AglPtlConstrainer {
    char pad_00[4];
    struct RefObject ref;               /* 0x04: the counted base */
} AglPtlConstrainer;

struct RefPointer {
    AglPtlConstrainer *object;          /* 0x00 */
};

extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

/* Runs the deleting destructor of an object, if there is one. */
static __inline__ void DeleteObject(struct RefObject *self)
{
    if (self != 0) {
        const struct RefVtable *vtable = self->vtable;
        vtable->destructor((char *)self + vtable->destructorAdjustment, 3);
    }
}

static __inline__ void ReleaseObject(struct RefObject *self)
{
    if (--self->count <= 0)
        DeleteObject(self);
}

void _$_t10ApeTRefPtr1Z17AglPtlConstrainer(struct RefPointer *self, int flags)
{
    if (self->object != 0)
        ReleaseObject(&self->object->ref);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
