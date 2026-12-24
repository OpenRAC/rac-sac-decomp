/* func_00118D10 -- 172 bytes.
 *
 * A function of the boot executable at 0x00118D10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Performs a dynamic cast: reads the type descriptors through the given
 * accessor functions and calls the cast method of the object's type with the
 * object pointer and the wanted type.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__dynamic_cast.c.
 */

typedef struct {
    short delta;
    short index;
    void *(*fn)(void *self, void *desired, int require_public, void *objptr, void *sub, void *subptr);
} tEntry;

typedef struct {
    char pad0[0x10];
    tEntry dcast;
} tVtbl;

typedef struct {
    const char *name;
    tVtbl *vtable;
} tTypeInfo;

void *func_00118D10(tTypeInfo *(*getobj)(void), void *(*getdesired)(void), int require_public, void *objptr,
                     void *(*getsub)(void), void *subptr) {
    tTypeInfo *self;
    tEntry *e;
    void *obj;
    void *desired;
    void *sub;

    self = getobj();
    e = &self->vtable->dcast;
    obj = (char *)self + e->delta;
    desired = getdesired();
    sub = getsub();
    return e->fn(obj, desired, require_public, objptr, sub, subptr);
}
