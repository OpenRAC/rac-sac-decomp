/* Forward the elapsed time to the emitter's contained object. */

struct ContainerVtable {
    unsigned char prefix[0x10];
    short adjustment;
    void (*update)(void *object, float elapsed);
};

struct ParticleContainer {
    unsigned char prefix[0x44];
    const struct ContainerVtable *vtable;
};

struct ApeEmitterDef {
    unsigned char prefix[0x74];
    struct ParticleContainer *container;
};

void Update__13ApeEmitterDeff(struct ApeEmitterDef *emitter, float elapsed)
{
    struct ParticleContainer *container = emitter->container;
    const struct ContainerVtable *vtable = container->vtable;

    vtable->update((unsigned char *)container + vtable->adjustment, elapsed);
}
