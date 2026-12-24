/* AttachEffect__14EffectCallbackP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the effect to the callback manager of a moby. Fails when there is no moby,
 * when the low three bits of its flags are not 1 or when its type has no manager.
 */

typedef struct EffectCallback EffectCallback;

struct EffectCallback {
    EffectCallback *previous;       /* 0x00 */
    EffectCallback *next;           /* 0x04 */
};

typedef struct EffectCallbackManager {
    EffectCallback *head;           /* 0x00 */
} EffectCallbackManager;

typedef struct Moby Moby;

/* The functions of a moby type. */
typedef struct MobyFuncs {
    char pad_00[0x60];
    EffectCallbackManager *(*getEffectManager)(Moby *moby); /* 0x60 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    MobyFuncs *funcs;               /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x20];
    int flags;                      /* 0x64 */
};

extern void Add__21EffectCallbackManagerP14EffectCallback(EffectCallbackManager *self, EffectCallback *callback);

int AttachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby)
{
    if (moby == 0)
        return 0;
    if ((moby->flags & 7) != 1)
        return 0;
    if (moby->type->funcs->getEffectManager != 0) {
        Add__21EffectCallbackManagerP14EffectCallback(moby->type->funcs->getEffectManager(moby), self);
        return 1;
    }
    return 0;
}
