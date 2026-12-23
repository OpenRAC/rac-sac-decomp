/* Wrench_Update__FP4Mobyf -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the wrench: restarts the swing effects when the owner
 * changes state, draws the streak of the current swing (every other frame for the plain
 * wrench) and runs the throw.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    union {
        Moby *moby;                 /* 0x260 */
        long long flags;            /* 0x260 */
    } u;
    char pad_268[0x84C];
    short state;                    /* 0xAB4 */
    char pad_AB6[4];
    unsigned short previousState;   /* 0xABA */
} PLAYER;

typedef struct StreakHandles {
    short unk_00;                   /* 0x00 */
    unsigned char unk_02;           /* 0x02 */
    char pad_03[2];
    unsigned char unk_05;           /* 0x05 */
} StreakHandles;

typedef struct WrenchState {
    PLAYER *owner;                  /* 0x00 */
    char pad_04[0xC4];
    StreakHandles streak;      /* 0xC8 */
    char pad_CE[0xE];
    int throwDelay;                 /* 0xDC */
    char pad_E0[0x1C];
    unsigned char unk_FC;           /* 0xFC */
    unsigned char unk_FD;           /* 0xFD */
    unsigned char unk_FE;           /* 0xFE */
    char pad_FF;
    unsigned char lastState;        /* 0x100 */
    unsigned char lastPreviousState; /* 0x101 */
    char pad_102;
    unsigned char oddFrame;         /* 0x103 */
} WrenchState;

struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    WrenchState *state;             /* 0x58 */
};

extern unsigned char D_L03_002967E4;
extern unsigned char D_L03_002967E5;
extern int g_wrench_wrenchPower;

extern int ACTOR_IsInit__Fv(void);
extern void Wrench_SetWrenchPower__F12WRENCHPOWERS(int power);
extern void WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(short *handles, Moby *moby, const Moby *owner, int streak, int type);
extern int Wrench_StartWrenchThrow__FP4Moby(Moby *moby);
extern void Wrench_HandleThrow__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ int GetStreakType(void)
{
    int type = 0;

    switch (g_wrench_wrenchPower) {
    case 1:
        type = 1;
        break;
    case 2:
        type = 2;
        break;
    case 3:
        type = 3;
        break;
    case 4:
        type = 4;
        break;
    }
    return type;
}

void Wrench_Update__FP4Mobyf(Moby *self, float dt)
{
    WrenchState *state = self->state;
    PLAYER *owner = state->owner;
    int type;

    state->unk_FE = 0;
    if (!D_L03_002967E5 && ACTOR_IsInit__Fv()) {
        Wrench_SetWrenchPower__F12WRENCHPOWERS(g_wrench_wrenchPower);
        D_L03_002967E5 = 1;
    }

    if ((owner->state != state->lastState || owner->previousState != state->lastPreviousState)
        && !(owner->u.flags & (1LL << 43))) {
        /* The swings of one combo keep their effects running. */
        if (!((owner->state == 15 && state->lastState == 14)
              || (owner->state == 16 && state->lastState == 15)
              || (owner->state == 17 && state->lastState == 16))) {
            state->streak.unk_02 = 0;
            state->streak.unk_05 = 0;
            state->unk_FD = 0;
            state->unk_FC = 0;
            D_L03_002967E4 = 0;
        }
        state->lastState = owner->state;
        state->lastPreviousState = owner->previousState;
    }

    if (--state->throwDelay < 0)
        state->throwDelay = 0;

    type = GetStreakType();
    if (type != 0 || !state->oddFrame) {
        switch (owner->state) {
        case 10:
            WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(&state->streak.unk_00, self, owner->u.moby, 1, type);
            break;
        case 11:
            WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(&state->streak.unk_00, self, owner->u.moby, 2, type);
            break;
        case 16:
            WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(&state->streak.unk_00, self, owner->u.moby, 3, type);
            break;
        case 32:
            Wrench_StartWrenchThrow__FP4Moby(self);
            break;
        case 48:
            if (owner->previousState == 6)
                WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(&state->streak.unk_00, self, owner->u.moby, 0, type);
            break;
        case 29:
            if (owner->previousState == 5)
                WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(&state->streak.unk_00, self, owner->u.moby, 0, type);
            break;
        case 9:
            WrenchShared_UpdateStreak__FPsP4MobyPC4Moby18WrenchSharedStreak23WrenchShared_StreakType(&state->streak.unk_00, self, owner->u.moby, 0, type);
            break;
        case 15:
        case 20:
            break;
        default:
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) && MOBY_GetMobyAnim__FPC4Moby(self) != 0)
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.4f, 0, 1, 0.0f);
            break;
        }
    }

    if (self->phase != 0)
        Wrench_HandleThrow__FP4Moby(self);
    state->oddFrame = !state->oddFrame;
}
