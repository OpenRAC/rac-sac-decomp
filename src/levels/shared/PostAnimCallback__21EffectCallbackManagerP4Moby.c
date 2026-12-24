/* PostAnimCallback__21EffectCallbackManagerP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the post-animation method of every effect in the list. The next one is
 * read first, so that an effect may remove itself.
 */

struct Moby;
typedef struct EffectCallback EffectCallback;

typedef struct EffectCallbackVtbl {
    char pad_00[8];
    short delta;                    /* 0x08 */
    short index;
    void (*postAnim)(void *self, struct Moby *moby); /* 0x0C */
} EffectCallbackVtbl;

struct EffectCallback {
    EffectCallback *previous;       /* 0x00 */
    EffectCallback *next;           /* 0x04 */
    EffectCallbackVtbl *vtbl;       /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, struct Moby *moby)
{
    EffectCallback *callback = self->head;

    while (callback != 0) {
        EffectCallback *previous = callback->previous;

        callback->vtbl->postAnim((char *)callback + callback->vtbl->delta, moby);
        callback = previous;
    }
}
