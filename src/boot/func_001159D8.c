/* func_001159D8 -- 148 bytes.
 *
 * A function of the boot executable at 0x001159D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Dynamic cast step of a class with a single base. Returns the object pointer
 * when this class is the wanted type, otherwise asks the base class to
 * continue with the same arguments.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/dcast__C14__si_type_infoRC9type_infoiPvPC9type_infoT3.c.
 */

typedef struct {
    char pad0[0x10];
    short delta;
    char pad12[2];
    void *(*dcast)(void *self, void *desired, int require_public, void *objptr, void *sub, void *subptr);
} tVtbl;

typedef struct tTypeInfo {
    const char *name;
    tVtbl *vtable;
    struct tTypeInfo *base;
} tTypeInfo;

extern int func_00115900(const tTypeInfo *a, const tTypeInfo *b);

void *func_001159D8(const tTypeInfo *self, const tTypeInfo *desired,
                                                            int require_public, void *objptr,
                                                            const tTypeInfo *sub, void *subptr) {
    tTypeInfo *base;
    tVtbl *vt;

    if (func_00115900(self, desired)) {
        return objptr;
    }
    base = self->base;
    vt = base->vtable;
    return vt->dcast((char *)base + vt->delta, (void *)desired, require_public, objptr, (void *)sub, subptr);
}
