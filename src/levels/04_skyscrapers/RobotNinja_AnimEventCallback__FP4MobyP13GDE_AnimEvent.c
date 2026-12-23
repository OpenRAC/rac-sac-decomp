/* RobotNinja_AnimEventCallback__FP4MobyP13GDE_AnimEvent -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles an animation event of the ninja: an event with its first flag set starts
 * a short smoke trail and ends the status effects on the ninja.
 */

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;                    /* 0x00 */
    struct Effect *prev;                    /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                           /* 0x00 */
} EffectList;

typedef struct SmokeConfig SmokeConfig;

typedef struct NinjaContent {
    char pad_000[0x244];
    const SmokeConfig *smokeConfig;         /* 0x244 */
    char pad_248[0x89];
    signed char smokeFrames;                /* 0x2D1 */
    char pad_2D2[2];
    EffectList effects;                     /* 0x2D4 */
} NinjaContent;

typedef struct Moby {
    char pad_00[0x58];
    NinjaContent *content;                  /* 0x58 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x28];
    unsigned int flags;                     /* 0x28 */
} GDE_AnimEvent;

extern const char D_L04_002CE228[];
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

/* Two methods of an effect: ending it on the enemy tells whether it was still
 * running, removing it from the list returns nothing. */
typedef int (*EffectEndMethod)();

typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

int RobotNinja_AnimEventCallback__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    NinjaContent *content = self->content;

    if (event->flags & 1) {
        MOBY_GetMobyAnimTime__FPC4Moby(self);
        content->smokeFrames = 3;
        content->smokeConfig = (const SmokeConfig *)D_L04_002CE228;
        DestroyEffects(&content->effects, self);
    }
    return 0;
}
