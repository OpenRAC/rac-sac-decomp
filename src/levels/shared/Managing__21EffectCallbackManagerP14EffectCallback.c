struct EffectCallback {
    unsigned char reserved[4];
    struct EffectCallback *link;
};

struct EffectCallbackManager {
    const struct EffectCallback *root;
};

int Managing__21EffectCallbackManagerP14EffectCallback(
    const struct EffectCallbackManager *manager, struct EffectCallback *callback)
{
    if (callback->link != 0) {
        do {
            callback = callback->link;
        } while (callback->link != 0);
    }
    return callback == manager->root;
}
