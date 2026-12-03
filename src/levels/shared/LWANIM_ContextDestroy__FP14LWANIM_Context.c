struct AnimationVtable {
    unsigned char prefix[0x10];
    short destructor_adjustment;
    void (*destroy)(void *animation, int flags);
};

struct Animation {
    unsigned char prefix[0x24];
    const struct AnimationVtable *vtable;
};

struct LWANIM_Context {
    unsigned char prefix[8];
    struct Animation *animation;
};

void LWANIM_ContextDestroy__FP14LWANIM_Context(struct LWANIM_Context *context)
{
    struct Animation *animation = context->animation;

    if (animation != 0) {
        const struct AnimationVtable *vtable = animation->vtable;
        vtable->destroy((unsigned char *)animation + vtable->destructor_adjustment, 3);
    }
}
