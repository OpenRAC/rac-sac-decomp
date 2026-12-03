struct Moby;
struct Vec3;

struct Vtable {
    unsigned char reserved[0x10];
    short adjustment;
    void (*invoke)(void *object, struct Moby *moby);
};

struct Object {
    unsigned char reserved[0x4];
    const struct Vtable *vtable;
};

void Reflect__25DopplegangerMortarContentP4MobyPC4VEC3N22(struct Object *object, struct Moby *moby, const struct Vec3 *position, const struct Vec3 *normal, const struct Vec3 *velocity)
{
    const struct Vtable *vtable = object->vtable;
    void *receiver = (unsigned char *)object + vtable->adjustment;

    vtable->invoke(receiver, moby);
}
