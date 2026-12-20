/* __as__t10ApeTRefPtr1Z16AglIPtlContainerP16AglIPtlContainer -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replace a retained reference and release the previous object through its
 * vtable, unless it is the same object already held.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial.c.
 */

struct RefObject;

struct RefVtable {
    unsigned char pad_00[0x28];
    short destructorAdjustment;             /* 0x28 */
    void (*destructor)(void *self);         /* 0x2C */
};

struct RefObject {
    unsigned char pad_00[0x44];
    const struct RefVtable *vtable;         /* 0x44 */
};

struct RefPointer {
    struct RefObject *object;
};

struct RefPointer *__as__t10ApeTRefPtr1Z16AglIPtlContainerP16AglIPtlContainer(
    struct RefPointer *self, struct RefObject *replacement)
{
    struct RefObject *previous = self->object;

    if (previous != replacement) {
        self->object = replacement;
        if (previous) {
            const struct RefVtable *vtable = previous->vtable;

            vtable->destructor((char *)previous + vtable->destructorAdjustment);
        }
    }
    return self;
}
