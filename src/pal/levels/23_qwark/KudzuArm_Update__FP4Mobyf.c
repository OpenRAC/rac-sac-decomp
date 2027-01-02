/* KudzuArm_Update__FP4Mobyf -- 576 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the kudzu arm: lets go of the nun bus it holds at the right moment of
 * the animation and returns to idle, or throws itself forward until it is gone.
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
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct KudzuArmParams {
    Moby *bus;                      /* 0x00 */
} KudzuArmParams;

typedef struct KudzuArmState {
    char pad_00[8];
    VEC3 velocity;                  /* 0x08 */
    char pad_14[4];
    float speed;                    /* 0x18 */
} KudzuArmState;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern void NunBus_Release__FP4Moby(Moby *moby);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);

#define FRAME_STEP (7.0f * (1.0f / 25.0f))

static __inline__ void ScaleVector(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

/* Goes back to the idle animation once the current one has played. */
static __inline__ void ReturnToIdle(Moby *self)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        self->mode = 0;
    }
}

void KudzuArm_Update__FP4Mobyf(Moby *self, float dt)
{
    KudzuArmParams *params = self->params;
    KudzuArmState *state = self->state;
    int mode = self->mode;

    if (mode == 0)
        return;

    if (mode == 1) {
        ReturnToIdle(self);
    } else if (mode == 2) {
        if (params->bus != 0
            && MOBY_GetMobyAnimTime__FPC4Moby(self) >= 5.0f / 3.0f) {
            NunBus_Release__FP4Moby(params->bus);
            params->bus = 0;
        }
        ReturnToIdle(self);
    } else if (mode == 3) {
        if (self->phase == 0) {
            if (params->bus != 0 && MOBY_GetMobyAnimTime__FPC4Moby(self) >= 5.0f / 3.0f) {
                NunBus_Release__FP4Moby(params->bus);
                params->bus = 0;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 2.0f) {
                const MATRIX4 *matrix = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);

                ScaleVector(&state->velocity, (const VEC3 *)&matrix->row[2], state->speed);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            const MATRIX4 *matrix = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);

            AddScaled((VEC3 *)&self->matrix.row[3], (const VEC3 *)&matrix->row[0],
                      state->speed * FRAME_STEP);
            self->timer += FRAME_STEP;
            if (self->timer >= 20.0f) {
                self->phase = 3;
                self->drawDistance = 75;
                self->timer = 0.0f;
            }
        }
    }
}
