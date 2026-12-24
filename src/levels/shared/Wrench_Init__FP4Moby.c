/* Wrench_Init__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the state of a new wrench, sets up the shared throw data, gives the
 * player the first-person position of the wrench and restores the saved power.
 * The whole state is cleared first. The effect list is still set to empty by its
 * constructor, which tests the state for null, and again at the end, and the owner,
 * the glow slots, unk_FC and the frame fields are zeroed once more, as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct WrenchShared {
    char pad_00[0xD8];
} WrenchShared;

typedef struct EffectCallbackManager {
    int head;                       /* 0x00 */
} EffectCallbackManager;

typedef struct WrenchState {
    void *owner;                    /* 0x000 */
    WrenchShared shared;            /* 0x004 */
    int throwDelay;                 /* 0x0DC */
    void *glow[6];                  /* 0x0E0 */
    char pad_0F8[4];
    unsigned char unk_FC;           /* 0x0FC */
    char pad_0FD[5];
    unsigned char boxBreakerFrames; /* 0x102 */
    unsigned char oddFrame;         /* 0x103 */
    int jumpAttackFrames;           /* 0x104 */
    int powerSound;                 /* 0x108 */
    EffectCallbackManager effects;  /* 0x10C */
} WrenchState;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} MobySub;

struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobySub *sub;                   /* 0x48 */
    char pad_4C[0xC];
    WrenchState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern void *g_pRatchetPlayer;
extern const VEC3 g_zeroVec3;
extern const VEC3 D_L03_002D89E8;
typedef struct SoundHandle {
    int value;                      /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern int g_wrench_wrenchPower;

extern void *memset(void *dst, int value, unsigned int size);
extern void WrenchShared_Init__FP12WrenchShared(WrenchShared *self);
extern void Wrench_PostAnimCallback__FP4Moby(Moby *moby);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

/* Constructs the state in memory that is already there. */
static __inline__ WrenchState *Construct(WrenchState *self)
{
    if (self != 0)
        self->effects.head = 0;
    return self;
}

int Wrench_Init__FP4Moby(Moby *self)
{
    WrenchState *state = self->state;
    unsigned int i;

    memset(state, 0, sizeof(WrenchState));
    Construct(state);
    state->owner = 0;
    WrenchShared_Init__FP12WrenchShared(&state->shared);
    self->sub->postAnim = Wrench_PostAnimCallback__FP4Moby;
    self->phase = 0;
    state->unk_FC = 0;
    for (i = 0; i < 6; i++)
        state->glow[i] = 0;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pRatchetPlayer, &D_L03_002D89E8, &g_zeroVec3, 1.2f, 0.3f, 10.0f, 0);
    self->flags |= 0x40000;
    state->boxBreakerFrames = 0;
    state->jumpAttackFrames = 0;
    state->oddFrame = 0;
    state->effects.head = 0;
    state->powerSound = G_invalidSoundHandle.value;
    g_wrench_wrenchPower = GLOBAL_GetFlag__FUiUc(0xCC, 0xFF);
    return 1;
}
