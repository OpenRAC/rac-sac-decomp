/* func_00115A70 -- 472 bytes.
 *
 * A function of the boot executable at 0x00115A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the object pointer when this class is the wanted type. Otherwise
 * walks the list of direct bases, skips a non-public base when public access
 * is required, computes the base subobject (through a pointer for a virtual
 * base) and asks that base to continue. Returns 0 when two different
 * subobjects lead to the wanted type and the known source subobject does not
 * decide between them.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/dcast__C17__class_type_infoRC9type_infoiPvPC9type_infoT3.c.
 */

typedef struct {
    char pad0[0x10];
    short delta;
    char pad12[2];
    void *(*dcast)(void *self, const void *desired, int require_public, void *objptr, const void *sub, void *subptr);
} type_vtbl;

typedef struct type_node {
    const char *name;
    type_vtbl *vtable;
} type_node;

typedef struct {
    type_node *base;
    unsigned int offset : 29;
    unsigned int is_virtual : 1;
    unsigned int access : 2;
} base_entry;

typedef struct {
    const char *name;
    type_vtbl *vtable;
    base_entry *base_list;
    unsigned int n_bases;
} class_node;

extern int func_00115900(const type_node *a, const type_node *b);

void *func_00115A70(const class_node *self, const type_node *desired,
                                                               int require_public, void *objptr,
                                                               const type_node *sub, void *subptr)
{
    void *found;
    unsigned int i;

    if (func_00115900((const type_node *)self, desired))
        return objptr;

    found = 0;
    for (i = 0; i < self->n_bases; i++) {
        void *p;
        type_node *base;

        if (require_public && self->base_list[i].access != 1)
            continue;
        p = (char *)objptr + self->base_list[i].offset;
        if (self->base_list[i].is_virtual)
            p = *(void **)p;
        base = self->base_list[i].base;
        p = base->vtable->dcast((char *)base + base->vtable->delta, desired, require_public, p, sub, subptr);
        if (p) {
            if (found == 0) {
                found = p;
            } else if (found != p) {
                if (sub) {
                    void *old_sub = desired->vtable->dcast((char *)desired + desired->vtable->delta, sub, 1, found, 0, 0);
                    void *new_sub = desired->vtable->dcast((char *)desired + desired->vtable->delta, sub, 1, p, 0, 0);

                    if (old_sub != new_sub) {
                        if (old_sub == subptr)
                            continue;
                        if (new_sub == subptr) {
                            found = p;
                            continue;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return found;
}
