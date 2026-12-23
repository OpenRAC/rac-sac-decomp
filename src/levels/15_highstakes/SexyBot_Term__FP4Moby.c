/* SexyBot_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends and deletes every effect that is still attached to the robot.
 */

typedef struct Moby Moby;
typedef struct EffectCallback EffectCallback;

typedef struct VTableSlot {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void *func;                     /* 0x04 */
} VTableSlot;

struct EffectCallback {
    char pad_00[8];
    const VTableSlot *vtable;       /* 0x08 */
};

typedef struct EffectCallbackManager {
    EffectCallback *first;          /* 0x00 */
} EffectCallbackManager;

struct Moby {
    char pad_00[0x58];
    EffectCallbackManager *effects; /* 0x58 */
};

/* Calls a virtual method of an effect with the object it belongs to. */
#define CALL_EFFECT(type, effect, slot, moby) \
    ((type (*)(void *, Moby *))(effect)->vtable[slot].func)( \
        (char *)(effect) + (effect)->vtable[slot].delta, moby)

void SexyBot_Term__FP4Moby(Moby *self)
{
    EffectCallbackManager *effects = self->effects;

    while (effects->first != 0) {
        EffectCallback *effect = effects->first;

        CALL_EFFECT(int, effect, 4, self);
        CALL_EFFECT(void, effect, 2, self);
    }
}
