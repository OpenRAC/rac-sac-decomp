/* Yeti_Init__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the yeti unless the second vehicle challenge is running, and puts it at the start
 * of its first animation, waiting without a boulder. Returns -1 to have it removed.
 */

typedef struct Animation Animation;

/* One entry of a C++ virtual table. */
typedef struct {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*function)(void *self, float time);        /* 0x04 */
} VirtualEntry;

struct Animation {
    char pad_00[0x24];
    const VirtualEntry *table;              /* 0x24 */
};

typedef struct MobySub {
    Animation *animation;                   /* 0x00 */
} MobySub;

typedef struct YetiParams {
    void *section;                          /* 0x00 */
    void *trigger;                          /* 0x04 */
} YetiParams;

typedef struct YetiState {
    struct Moby *boulder;                   /* 0x00 */
} YetiState;

typedef struct Moby {
    char pad_00[0x48];
    MobySub *sub;                           /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[0x04];
    YetiParams *params;                     /* 0x54 */
    YetiState *state;                       /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;                     /* 0x64 */
} Moby;

extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ void SetObjectVisible(Moby *moby, int visible)
{
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, visible, 0);
    }
}

/* Puts the moby at the start of an animation, its other animation object included. */
static __inline__ void ResetAnimation(Moby *moby, unsigned int anim, float time)
{
    Animation *animation;

    MOBY_SnapMobyAnim__FP4MobyUif(moby, anim, time);
    animation = moby->sub->animation;
    if (animation != 0) {
        animation->table[7].function((char *)animation + animation->table[7].delta, time);
    }
}

int Yeti_Init__FP4Moby(Moby *self)
{
    float time;

    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2) {
        SetObjectVisible(self, 0);
        return -1;
    }
    SetObjectVisible(self, 1);
    if (self->params->section == 0) {
        return 0;
    }
    if (self->params->trigger == 0) {
        return 0;
    }
    time = 0.0f;
    ResetAnimation(self, 0, time);
    self->flags |= 0x820;
    self->state->boulder = 0;
    return 1;
}
