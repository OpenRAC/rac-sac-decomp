/* __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replace a retained reference and release the previous object through its
 * vtable.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit.c.
 */

struct RefObject;

struct RefVtable {
    unsigned char pad_00[0x10];
    short destructorAdjustment;             /* 0x10 */
    void (*destructor)(void *self);         /* 0x14 */
};

struct RefObject {
    short count;                            /* 0x00 */
    unsigned char pad_02[0x0A];
    const struct RefVtable *vtable;         /* 0x0C */
};

struct RefPointer {
    struct RefObject *object;
};

struct RefPointer *__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(
    struct RefPointer *self, struct RefObject *replacement)
{
    struct RefObject *previous = self->object;

    if (previous != replacement) {
        self->object = replacement;
        if (replacement)
            ++replacement->count;
        if (previous) {
            const struct RefVtable *vtable = previous->vtable;

            vtable->destructor((char *)previous + vtable->destructorAdjustment);
        }
    }
    return self;
}
