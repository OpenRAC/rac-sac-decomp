/* OperaDamQwark_Init__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the opera dam's Qwark up: registers him in a global, resolves his links,
 * resets his state and sets up its damped spring. Returns 0 when a link cannot be
 * resolved, 1 otherwise.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct TieLink {
    struct Tie *tie;                /* 0x00 */
} TieLink;

typedef struct SpringCoef {
    float coef[4];                  /* 0x00 */
} SpringCoef;

typedef struct DamQwarkParams {
    MobyLink owner;                 /* 0x00 */
    TieLink ties[3];                /* 0x04 */
} DamQwarkParams;

typedef struct DamQwarkState {
    int unk_00;                     /* 0x00 */
    char pad_04[0xA];
    unsigned char unk_0E;           /* 0x0E */
    char pad_0F;
    struct Moby *owner;             /* 0x10 */
    int unk_14;                     /* 0x14 */
    float unk_18;                   /* 0x18 */
    float progress;                 /* 0x1C */
    float unk_20;                   /* 0x20 */
    SpringCoef spring;              /* 0x24 */
    int unk_34;                     /* 0x34 */
    int targetId;                   /* 0x38 */
} DamQwarkState;

typedef struct Moby {
    char pad_00[0x54];
    DamQwarkParams *params;         /* 0x54 */
    DamQwarkState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern Moby *D_L18_00214210;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness,
                                                         float damping, float step);

int OperaDamQwark_Init__FP4Moby(Moby *self)
{
    DamQwarkParams *params = self->params;
    DamQwarkState *state = self->state;
    unsigned int i;

    D_L18_00214210 = self;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->owner, 0))
        return 0;
    for (i = 0; i < 3; i++) {
        if (!MOBY_InitTieLink__FP7TieLink(&params->ties[i]))
            return 0;
    }
    state->unk_0E = 2;
    state->owner = self;
    state->unk_14 = 0;
    state->unk_00 = 0;
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->spring, 15.0f, 3.5f, 1.0f / 25.0f);
    state->progress = 0.0f;
    state->unk_34 = 0;
    state->unk_20 = 0.0f;
    state->targetId = 0;
    state->unk_18 = 0.0f;
    self->flags |= 0x30;
    return 1;
}
