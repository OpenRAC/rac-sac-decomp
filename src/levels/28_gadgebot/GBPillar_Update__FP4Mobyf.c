/* GBPillar_Update__FP4Mobyf -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drives the pillar from its wheel or its button, lets it sink when neither is
 * used, locks it at the top if asked to and plays its sound while it moves.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct PillarParams {
    struct Moby *widget;                    /* 0x00 */
    struct Moby *wheel;                     /* 0x04 */
    struct Moby *attached;                  /* 0x08 */
    float height;                           /* 0x0C */
    char pad_10[4];
    unsigned char falls;                    /* 0x14 */
    unsigned char locksAtTop;               /* 0x15 */
    unsigned char staysActive;              /* 0x16 */
} PillarParams;

typedef struct GridEntry {
    unsigned short index;                   /* 0x00, 0xFFFF when it is in no grid */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *moby;                /* 0x04 */
} GridEntry;

typedef struct PillarState {
    int atTop;                              /* 0x00 */
    GridEntry entry;                        /* 0x04 */
    float speed;                            /* 0x0C */
    unsigned int sound;                     /* 0x10 */
    unsigned char activated;                /* 0x14 */
} PillarState;

typedef struct MATRIX4 {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    PillarParams *params;                   /* 0x54 */
    PillarState *state;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern unsigned int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L28_00338DB0[];

extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern Moby *GadgetBot_IsPlayerInWheel__Fv(void);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern void GadgetBot_GetWheelSpeed__FP4MobyPf(Moby *bot, float *speed);
extern void GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(Moby *wheel, int (*canMove)(Moby *, int), Moby *target);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern int GBPillar_CanMove__FP4Mobyb(Moby *self, int up);
extern void GBPillar_Move__FP4Mobyf(Moby *self, float distance);
extern int GBPillar_FallIfNecessary__FP4Moby(Moby *self);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsZero(float a)
{
    Bool result;

    result.value = __builtin_fabsf(a) <= 0.00001f;
    return result;
}

static __inline__ Bool IsNear(float a, float b)
{
    return IsZero(a - b);
}

static __inline__ void SetActivated(PillarState *state, int activated)
{
    state->activated = activated;
}

void GBPillar_Update__FP4Mobyf(Moby *self, float dt)
{
    PillarParams *params = self->params;
    PillarState *state = self->state;
    Moby *widget = params->widget;
    Moby *wheel = params->wheel;
    unsigned char moved = 0;

    if (wheel != 0 && GadgetBot_IsPlayerInWheel__Fv() == wheel) {
        float speed;

        GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(wheel, GBPillar_CanMove__FP4Mobyb, self);
        GadgetBot_GetWheelSpeed__FP4MobyPf(GadgetBot_GetPlayer__Fv(), &speed);
        if (!IsZero(speed).value) {
            GBPillar_Move__FP4Mobyf(self, state->speed * speed);
            moved = 1;
        } else {
            moved = GBPillar_FallIfNecessary__FP4Moby(self) != 0;
        }
    }
    if (widget != 0) {
        if ((params->staysActive && state->activated) || GadgetBotWidgetShared_IsActive__FP4Moby(widget)) {
            GBPillar_Move__FP4Mobyf(self, state->speed);
            SetActivated(state, 1);
            moved = 1;
        } else if (GBPillar_FallIfNecessary__FP4Moby(self)) {
            moved = 1;
        }
    }
    if (params->locksAtTop
        && IsNear(self->matrix.pos.y, LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos.y + params->height).value) {
        state->atTop = 1;
        self->flags |= 0x10;
    } else if (moved) {
        if (state->sound == G_invalidSoundHandle) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L28_00338DB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
    } else if (state->sound != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
}
