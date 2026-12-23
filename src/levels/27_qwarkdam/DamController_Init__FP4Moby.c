/* DamController_Init__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the dam level controller, registers the callback for
 * the last enemy wave and restores the progress of the level.
 */

typedef struct {
    struct Moby *moby;
} MobyLink;

typedef struct {
    int trigger;
} TriggerLink;

typedef struct {
    MobyLink unk_00;       /* 0x00 */
    MobyLink wave;         /* 0x04 */
    MobyLink unk_08;       /* 0x08 */
    MobyLink unk_0C;       /* 0x0C */
    TriggerLink trigger;   /* 0x10 */
    MobyLink unk_14;       /* 0x14 */
    MobyLink unk_18;       /* 0x18 */
    MobyLink unk_1C;       /* 0x1C */
    MobyLink links[20];    /* 0x20 */
} Params;

typedef struct {
    char pad_00[0x6C];
    int unk_6C; /* 0x6C */
    int unk_70; /* 0x70 */
    int unk_74; /* 0x74 */
} State;

typedef struct Moby {
    char pad_00[0x54];
    Params *params;     /* 0x54 */
    State *state;       /* 0x58 */
    char pad_5C[8];
    int flags;          /* 0x64 */
} Moby;

typedef struct {
    char pad_0000[0xF754];
    unsigned char unk_F754; /* 0xF754 */
    unsigned char unk_F755; /* 0xF755 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char g_moby_firstInit;
extern Moby *D_L27_0020B730;
extern unsigned char D_L27_002AECAD;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void DamController_LevelCompleted__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *owner, void (*completed)(Moby *));
extern void BOLTACTOR_EnableBoltSpews__Fb(int enable);

int DamController_Init__FP4Moby(Moby *self)
{
    Params *params = self->params;
    State *state = self->state;
    unsigned int i;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_00, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_08, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_0C, 0)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_14, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_18, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_1C, 0)) {
        return 0;
    }
    EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, DamController_LevelCompleted__FP4Moby);
    self->flags &= ~0x10;
    D_L27_0020B730 = self;
    BOLTACTOR_EnableBoltSpews__Fb(0);
    state->unk_6C = 0;
    state->unk_70 = 0;
    if (g_moby_firstInit && !GLOBAL_GetFlagBit__FUiUc(0x1F, 2)) {
        D_L27_002AECAD = 1;
    }
    for (i = 0; i < 20; i++) {
        if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->links[i], 0)) {
            return 0;
        }
    }
    if (pGV->unk_F755 && pGV->unk_F754) {
        state->unk_74 = 6;
    } else {
        state->unk_74 = 0;
    }
    return 1;
}
