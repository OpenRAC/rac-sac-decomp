/* Lvl08Spike_Update__FP4Mobyf -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drives the spike one step further into the ground each time the player lands on
 * it, hurting the arm it is planted in; after the third time it stays down.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
} Moby;

typedef struct SpikeParams {
    Moby *arm;                      /* 0x00 */
} SpikeParams;

typedef struct SpikeState {
    char pad_00[8];
    float speed;                    /* 0x08 */
    unsigned int hits;              /* 0x0C */
} SpikeState;

typedef struct PLAYER {
    char pad_00[0x22C];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;             /* 0x264 */
} PLAYER;

typedef struct SpikeTuning {
    float acceleration;             /* 0x00 */
    float deceleration;             /* 0x04 */
    float maxSpeed;                 /* 0x08 */
} SpikeTuning;

extern PLAYER *g_pActivePlayer;
extern SpikeTuning D_L23_00243B90;
extern float fabsf(float x);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed,
    float acceleration, float deceleration, float maxSpeed);
extern void KudzuArm_Damage__FP4Moby(Moby *arm);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void KudzuHelp_AlertNoseConeFinished__Fv(void);

static __inline__ int IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ int IsStandingOn(const PLAYER *player, const Moby *moby)
{
    return (player->flags & 2) && player->ground == moby;
}

void Lvl08Spike_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    SpikeParams *params = self->params;
    SpikeState *state = self->state;

    if (self->mode == 0) {
        int pressed = IsStandingOn(player, self);

        if (self->phase == 0) {
            if (!pressed)
                self->phase = 1;
        } else if (self->phase == 1) {
            if (pressed) {
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xAAAC331B, 0,
                    1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                state->speed = 0.0f;
                state->hits++;
                self->mode = 1;
                self->target = 0;
                KudzuArm_Damage__FP4Moby(params->arm);
            }
        }
    } else if (self->mode == 1) {
        unsigned char arrived;
        float target = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->row[3].y - state->hits;

        GU_AccelDescelFrameCorrect__FPffT0fff(&self->matrix.row[3].y, target, &state->speed,
            D_L23_00243B90.acceleration, D_L23_00243B90.deceleration, D_L23_00243B90.maxSpeed);
        arrived = IsNear(self->matrix.row[3].y, target);
        if (arrived) {
            if (state->hits >= 3) {
                KudzuHelp_AlertNoseConeFinished__Fv();
                self->mode = 2;
                self->flags |= 0x10;
            } else {
                self->mode = 0;
            }
            self->phase = 0;
        }
    }
}
