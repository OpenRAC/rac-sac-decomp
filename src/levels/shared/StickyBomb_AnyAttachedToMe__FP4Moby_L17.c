/* StickyBomb_AnyAttachedToMe__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first live sticky bomb whose effect is managed by the given
 * object, or 0 when there is none.
 */

struct Moby;
struct EffectCallbackManager;

typedef struct MobyClass {
    char pad_00[0x60];
    struct EffectCallbackManager *(*getEffects)(struct Moby *moby); /* 0x60 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *mobyClass;       /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    void *state;                /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct StickyBombPool {
    char pad_00[0x0C];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x3C - 0x10];
    unsigned int count;         /* 0x3C */
} StickyBombPool;

extern StickyBombPool *D_L17_001FA918;
extern int Managing__21EffectCallbackManagerP14EffectCallback(
    struct EffectCallbackManager *self, void *effect);

Moby *StickyBomb_AnyAttachedToMe__FP4Moby(Moby *moby)
{
    Moby *bomb = D_L17_001FA918->mobys;
    struct EffectCallbackManager *effects;
    unsigned int i;

    if (moby->type->mobyClass->getEffects != 0) {
        effects = moby->type->mobyClass->getEffects(moby);
        if (effects == 0) {
            return 0;
        }
        for (i = 0; i < D_L17_001FA918->count; i++, bomb++) {
            if ((bomb->flags & 1)
                && Managing__21EffectCallbackManagerP14EffectCallback(effects, bomb->state)) {
                return bomb;
            }
        }
    }
    return 0;
}
