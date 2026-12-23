/* __as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the smart pointer refer to another constrainer: takes a reference on
 * the new one and releases the old one, which is destroyed with its last
 * reference.
 */

/* Virtual table; each method has the adjustment of `this` in front. */
typedef struct RefVtable {
    char pad_00[0x8];
    short destructorDelta;                  /* 0x08 */
    short destructorIndex;
    void (*destructor)(void *self, int flags);  /* 0x0C */
} RefVtable;

typedef struct RefCounted {
    short refCount;                         /* 0x00 */
    const RefVtable *vtable;                /* 0x04 */
} RefCounted;

typedef struct AglPtlConstrainer {
    int field_00;                           /* 0x00 */
    RefCounted ref;                         /* 0x04 */
} AglPtlConstrainer;

typedef struct ConstrainerPtr {
    AglPtlConstrainer *object;
} ConstrainerPtr;

static __inline__ void Destroy(RefCounted *self)
{
    if (self != 0)
        self->vtable->destructor((char *)self + self->vtable->destructorDelta, 3);
}

static __inline__ void Release(RefCounted *self)
{
    if (--self->refCount <= 0)
        Destroy(self);
}

ConstrainerPtr *__as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(ConstrainerPtr *self, AglPtlConstrainer *object)
{
    AglPtlConstrainer *previous = self->object;

    if (previous != object) {
        self->object = object;
        if (object != 0)
            object->ref.refCount++;
        if (previous != 0)
            Release(&previous->ref);
    }
    return self;
}
