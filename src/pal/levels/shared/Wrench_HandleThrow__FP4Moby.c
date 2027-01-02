/* Wrench_HandleThrow__FP4Moby -- 624 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the throw of the wrench: lets it go at the right moment of the swing with
 * the glow of its power, keeps it flying until it is back, then ends the throw.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x60];
    VEC3 pos;                       /* 0x060 */
    char pad_06C[0x1F4];
    union {
        Moby *moby;                 /* 0x260 */
        long flags;            /* 0x260 */
    } u;
    char pad_268[0x154];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x6F4];
    short state;                    /* 0xAB4 */
} PLAYER;

typedef struct WrenchShared {
    char pad_00[0x80];
    float returnTime;               /* 0x80 */
    char pad_84[0x40];
} WrenchShared;

typedef struct WrenchState {
    PLAYER *owner;                  /* 0x00 */
    WrenchShared shared;            /* 0x04 */
    char pad_C8[0x14];
    int throwDelay;                 /* 0xDC */
} WrenchState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    WrenchState *state;             /* 0x58 */
};

typedef struct WrenchSharedParams { char data[4]; } WrenchSharedParams;
extern int g_wrench_wrenchPower;
extern unsigned int g_frameCount;
extern VEC3 g_player_secondaryBoltMagnetPos;
extern const WrenchSharedParams D_L03_002D8A58[];
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char restart, unsigned char loop, float start);
extern void WrenchShared_ThrowStart__FP12WrenchSharedP4MobyT1PC4VEC3(WrenchShared *shared, Moby *moby, Moby *owner, const VEC3 *target);
extern int WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams(WrenchShared *shared, Moby *moby, Moby *owner, const WrenchSharedParams *params);
extern void WrenchShared_ThrowStop__FP12WrenchShared(WrenchShared *shared);
extern void Wrench_AddGlow__FP4MobyUi(Moby *moby, unsigned int color);
extern void Wrench_RemoveGlow__FP4Moby(Moby *moby);
extern void SludgeArmor_SpawnFlung__FPC4VEC3b(const VEC3 *pos, int big);
extern void FIRSTPERSON_SetShogun__FP6PLAYERb(PLAYER *player, int on);

/* Color of the glow for the current wrench power. */
static __inline__ unsigned int GetGlowColor(void)
{
    unsigned int color = 0xAA22AADD;

    if (g_wrench_wrenchPower == 2)
        color = 0xFFFFFF89;
    else if (g_wrench_wrenchPower == 1)
        color = 0xFF002080;
    else if (g_wrench_wrenchPower == 3)
        color = 0xFFC47AAB;
    else if (g_wrench_wrenchPower == 4)
        color = 0xFF558C70;
    return color;
}

void Wrench_HandleThrow__FP4Moby(Moby *self)
{
    WrenchState *state = self->state;
    PLAYER *owner = state->owner;

    switch (self->phase) {
    case 0:
    case 1:
        if (MOBY_GetMobyAnimTime__FPC4Moby(owner->u.moby) >= 1.1f || owner->anim != 0x37) {
            owner->u.flags |= 1L << 43;
            WrenchShared_ThrowStart__FP12WrenchSharedP4MobyT1PC4VEC3(&state->shared, self, owner->u.moby, &state->owner->pos);
            Wrench_AddGlow__FP4MobyUi(self, GetGlowColor());
            self->phase = 2;
        }
        break;
    case 2:
        g_player_secondaryBoltMagnetPos = self->pos;
        if (WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams(&state->shared, self, owner->u.moby, D_L03_002D8A58)) {
            self->phase = 3;
            if (state->shared.returnTime < 1.0f && owner->anim == 0x37)
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(owner->u.moby, 0x37, 0.2f, 0, 1, 80.0f / 30.0f);
        }
        if (g_wrench_wrenchPower == 4 && g_frameCount % 3 == 0)
            SludgeArmor_SpawnFlung__FPC4VEC3b(&self->pos, 1);
        break;
    case 3:
        if (owner->state != 32)
            self->phase = 0;
        owner->u.flags &= ~(1L << 43);
        state->throwDelay = 25;
        FIRSTPERSON_SetShogun__FP6PLAYERb(state->owner, 0);
        Wrench_RemoveGlow__FP4Moby(self);
        WrenchShared_ThrowStop__FP12WrenchShared(&state->shared);
        break;
    }
}
