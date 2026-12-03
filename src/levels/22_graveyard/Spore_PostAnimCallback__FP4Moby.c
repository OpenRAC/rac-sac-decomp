/* Forward the animation callback to the embedded effect manager. */

struct EffectCallbackManager;

struct Moby {
    unsigned char prefix[0x58];
    unsigned char *runtimeData;
};

extern void PostAnimCallback__21EffectCallbackManagerP4Moby(
    struct EffectCallbackManager *manager, struct Moby *object);

void Spore_PostAnimCallback__FP4Moby(struct Moby *object)
{
    struct EffectCallbackManager *manager =
        (struct EffectCallbackManager *)(object->runtimeData + 0x30);

    PostAnimCallback__21EffectCallbackManagerP4Moby(manager, object);
}
