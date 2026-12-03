/* LEVEL19.REL 0x244BF0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x244C02 (40 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Moby;
struct Vec3;

struct Vtable {
    unsigned char reserved[0x10];
    short adjustment;
    void (*invoke)(void *object);
};

struct Object {
    unsigned char reserved[0x4];
    const struct Vtable *vtable;
};

void Reflect__25DopplegangerMortarContentP4MobyPC4VEC3N22(struct Object *object, struct Moby *moby, const struct Vec3 *position, const struct Vec3 *normal, const struct Vec3 *velocity)
{
    const struct Vtable *vtable = object->vtable;
    void *receiver = (unsigned char *)object + vtable->adjustment;

    vtable->invoke(receiver);
}
