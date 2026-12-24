/* StickyBomb_Create__FP4Mobyb -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a sticky bomb at the given object and registers its effect with the
 * object's effect manager; the bomb is destroyed when there is no manager.
 * The retail code does not stop there: it still calls the missing getter and
 * still registers the effect, and so does this source.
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

typedef struct StickyBombContent {
    char pad_00[0x1C];
    struct Moby *target;        /* 0x1C */
} StickyBombContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    StickyBombContent *state;   /* 0x58 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(
    unsigned int type, unsigned int id, const void *matrix, unsigned char flags);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Add__21EffectCallbackManagerP14EffectCallback(
    struct EffectCallbackManager *self, StickyBombContent *effect);

Moby *StickyBomb_Create__FP4Mobyb(Moby *moby, int alternate)
{
    struct EffectCallbackManager *(*getEffects)(Moby *moby);
    struct EffectCallbackManager *effects;
    StickyBombContent *content;
    Moby *bomb;

    bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x1A64EFCF, 0x1A64EFCF, moby, alternate != 0);
    if (bomb != 0) {
        content = bomb->state;
        content->target = moby;
        getEffects = moby->type->mobyClass->getEffects;
        if (getEffects == 0) {
            MOBY_DestroyMoby__FP4MobybN21(bomb, 1, 1, 1);
        }
        effects = getEffects(content->target);
        if (effects == 0) {
            MOBY_DestroyMoby__FP4MobybN21(bomb, 1, 1, 1);
        }
        Add__21EffectCallbackManagerP14EffectCallback(effects, content);
    }
    return bomb;
}
