/* Remove__21EffectCallbackManagerP14EffectCallback -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks a callback from the manager's list when the manager holds it.
 */

typedef struct EffectCallback EffectCallback;

struct EffectCallback {
    EffectCallback *previous;       /* 0x00 */
    EffectCallback *next;           /* 0x04 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

extern int Managing__21EffectCallbackManagerP14EffectCallback(const EffectCallbackManager *self, EffectCallback *callback);

void Remove__21EffectCallbackManagerP14EffectCallback(EffectCallbackManager *self, EffectCallback *callback)
{
    if (Managing__21EffectCallbackManagerP14EffectCallback(self, callback)) {
        if (callback == self->head)
            self->head = callback->previous;
        else
            callback->next->previous = callback->previous;
        if (callback->previous)
            callback->previous->next = callback->next;
        callback->previous = 0;
        callback->next = 0;
    }
}
