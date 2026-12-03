/* Forward the physics disable operation when the object is present. */

struct PhysicsVtable {
    unsigned char prefix[0x38];
    short adjustment;
    void (*operation)(void *physics);
};

struct PhysicsObject {
    const struct PhysicsVtable *vtable;
};

struct ApeInstance {
    unsigned char prefix[0x120];
    struct PhysicsObject *physics;
};

void DisablePhysics__11ApeInstance(struct ApeInstance *instance)
{
    struct PhysicsObject *physics = instance->physics;

    if (physics) {
        const struct PhysicsVtable *vtable = physics->vtable;
        vtable->operation((unsigned char *)physics + vtable->adjustment);
    }
}
