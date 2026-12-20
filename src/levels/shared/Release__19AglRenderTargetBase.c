/* Release__19AglRenderTargetBase -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference to the render target and, when none are left, deletes
 * it through its virtual deleting destructor, using the safe-delete helper
 * that skips a null object and clears the pointer it was given.
 */

typedef struct AglRenderTargetBaseVtable {
    char pad_00[8];
    short delta;                    /* 0x08 */
    short index;                    /* 0x0A */
    void (*destroy)(void *self, int flags); /* 0x0C */
} AglRenderTargetBaseVtable;

typedef struct AglRenderTargetBase {
    short refCount;                 /* 0x00 */
    char pad_02[0xA];
    AglRenderTargetBaseVtable *vtable;  /* 0x0C */
} AglRenderTargetBase;

static __inline__ void SafeDelete(AglRenderTargetBase **object)
{
    AglRenderTargetBase *target = *object;

    if (target) {
        AglRenderTargetBaseVtable *vtable = target->vtable;

        vtable->destroy((char *)target + vtable->delta, 3);
        *object = 0;
    }
}

void Release__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    if (--self->refCount <= 0)
        SafeDelete(&self);
}
