/* Forward the animation callback with its owning object. */

struct EffectCallbackManager;

struct Moby {
    unsigned char prefix[0x58];
    struct EffectCallbackManager *effects;
};

extern void PostAnimCallback__21EffectCallbackManagerP4Moby(
    struct EffectCallbackManager *self, struct Moby *object);

void TreehouseMonocleTarget_PostAnimCallback__FP4Moby(struct Moby *self)
{
    PostAnimCallback__21EffectCallbackManagerP4Moby(self->effects, self);
}
