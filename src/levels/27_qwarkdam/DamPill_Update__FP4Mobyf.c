/* DamPill_Update__FP4Mobyf -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a pill: it chases until a leak needs it, then goes there and swells into a sponge.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

/* Steering state at the start of every navigating enemy. */
typedef struct Navigate {
    float target_x;                 /* 0x00 */
    float target_z;                 /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    char pad_10[0xC];
    float speed;                    /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
    char pad_28[0x10];
} Navigate;

typedef struct DamPillState {
    Navigate navigate;              /* 0x00 */
    struct Moby *controller;        /* 0x38 */
    struct Moby *leak;              /* 0x3C */
    float roll;                     /* 0x40 */
    unsigned int chaseId;           /* 0x44 */
    unsigned char hasLeak;          /* 0x48 */
} DamPillState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DamPillState *state;            /* 0x58 */
} Moby;

extern float G_yClampDist;
extern const struct NavigateParams D_L27_002429E0;

extern void DamPill_Draw__F10DRAW_LayerPv(int layer, void *data);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int, void *),
                                                                           void *data);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int id);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby,
                                                                      const struct NavigateParams *params,
                                                                      unsigned int flags, float yClamp);
extern Moby *DamPill_SearchForLeaks__Fv(void);
extern void DamPill_GoToLeak__FP4MobyT0(Moby *pill, Moby *leak);
extern Moby *DamSponge_Spawn__FP4VEC4P4Moby(VEC4 *pos, Moby *leak);
extern void DamLeak_TransferPlugClaim__FP4MobyN20(Moby *leak, Moby *from, Moby *to);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void StopNavigating(Navigate *navigate)
{
    navigate->speed = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->unk_08 = 0.0f;
    navigate->unk_0C = 0.0f;
}

void DamPill_Update__FP4Mobyf(Moby *self, float dt)
{
    DamPillState *state = self->state;

    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(7, DamPill_Draw__F10DRAW_LayerPv, self);
    if (self->mode == 0) {
        Moby *leak;

        EnemyController_UpdateChase__FP4MobyUi(state->controller, state->chaseId);
        if (!Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(&state->navigate, self, &D_L27_002429E0, 0x44,
                                                                        G_yClampDist))
            StopNavigating(&state->navigate);
        leak = DamPill_SearchForLeaks__Fv();
        if (leak != 0)
            DamPill_GoToLeak__FP4MobyT0(self, leak);
    } else if (self->mode == 1) {
        if (!Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(&state->navigate, self, &D_L27_002429E0, 0x44,
                                                                       G_yClampDist)) {
            Moby *sponge = DamSponge_Spawn__FP4VEC4P4Moby(&self->pos, state->hasLeak ? state->leak : 0);

            if (sponge != 0 && state->hasLeak)
                DamLeak_TransferPlugClaim__FP4MobyN20(state->leak, self, sponge);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
