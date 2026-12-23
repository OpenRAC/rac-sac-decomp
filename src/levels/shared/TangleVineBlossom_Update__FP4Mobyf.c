/* TangleVineBlossom_Update__FP4Mobyf -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the blossom from a disguised player and runs it: fly, open, stay open
 * and capture while its time lasts, then wilt and disappear.
 */

typedef struct PLAYER PLAYER;

typedef struct {
    char pad_00[0x5C];
} MoverMoby;

typedef struct {
    char pad_00[0x44];
    MoverMoby mover;        /* 0x44 */
} TangleVineBlossomState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    TangleVineBlossomState *state;  /* 0x58 */
    char pad_5C[8];
    int flags;              /* 0x64 */
    char pad_68[8];
    float timeLeft;         /* 0x70 */
    unsigned short groupMask;       /* 0x74 */
} Moby;

extern PLAYER *g_pActivePlayer;

extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void TangleVineBlossom_UpdateFly__FP4Moby(Moby *self);
extern void TangleVineBlossom_Capture__FP4Moby(Moby *self);
extern void TangleVineBlossom_EffectIdle__FP4Moby(Moby *self);
extern void TangleVineBlossom_EffectWilt__FP4Moby(Moby *self);
extern void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *mover);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void TangleVineBlossom_Update__FP4Mobyf(Moby *self, float dt)
{
    TangleVineBlossomState *state = self->state;

    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer)) {
        self->flags |= 0x20;
    } else {
        self->flags &= ~0x20;
    }
    WEAPON_GetGroupMask__FRUsUii(&self->groupMask, 13, -1);
    switch (self->mode) {
    case 1:
        TangleVineBlossom_UpdateFly__FP4Moby(self);
        break;
    case 2:
        TangleVineBlossom_Capture__FP4Moby(self);
        self->timeLeft -= 1.0f;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 3;
        }
        MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
        break;
    case 3:
        TangleVineBlossom_EffectIdle__FP4Moby(self);
        TangleVineBlossom_Capture__FP4Moby(self);
        self->timeLeft -= 1.0f;
        if (self->timeLeft <= 0.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            self->mode = 4;
        }
        MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
        break;
    case 4:
        TangleVineBlossom_EffectWilt__FP4Moby(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
        break;
    }
}
