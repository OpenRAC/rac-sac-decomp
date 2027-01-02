/* LoomBloom_Update__FP4Mobyf -- 600 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a loom bloom: it opens, sprays pesticide upwards for a while, waits, closes
 * and finally kills the tangle vine it belongs to.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    void *type;                              /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct LoomBloomState {
    Moby *vine;                             /* 0x00 */
    float emitTime;                         /* 0x04 */
    int unk_08;                             /* 0x08 */
} LoomBloomState;

typedef struct PESTICIDE_ConeUpEmitter {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
    float floorY;                           /* 0x10 */
    const void *config;                     /* 0x14 */
} PESTICIDE_ConeUpEmitter;

extern const char D_L01_002AC7B8[];
extern int D_L01_0026C4C0;
extern float floorf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);
extern void EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(int system, const PESTICIDE_ConeUpEmitter *emitter, int count, float first, float step);
extern void LoomBloom_UpdateDamage__FP4Moby(Moby *moby);
extern void TangleVine_Die__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Emits the particles due this frame, when more than the least number, and keeps the
 * remainder. */
static __inline__ void EmitContinuous(int system, const PESTICIDE_ConeUpEmitter *emitter, float *start, float step, float least)
{
    float rate = 1.0f / step;
    float old = *start;
    float time = old + step;
    float count = floorf(time);

    if (count > least) {
        EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(system, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

void LoomBloom_Update__FP4Mobyf(Moby *self, float dt)
{
    LoomBloomState *state = self->state;

    switch (self->mode) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 1;
        }
        break;
    case 1: {
        PESTICIDE_ConeUpEmitter emitter;

        CopyVec3(&emitter.pos, &self->pos);
        emitter.floorY = emitter.pos.y + 0.3f;
        emitter.config = D_L01_002AC7B8;
        emitter.radius = 0.98f;
        EmitContinuous(D_L01_0026C4C0, &emitter, &state->emitTime, 50.0f * (1.0f / 50.0f), 0.0f);
        self->timer -= 1.0f;
        LoomBloom_UpdateDamage__FP4Moby(self);
        if (self->timer <= 0.0f) {
            self->mode = 2;
            self->timer = 75.0f;
        }
        break;
    }
    case 2:
        LoomBloom_UpdateDamage__FP4Moby(self);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = 3;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 3:
        LoomBloom_UpdateDamage__FP4Moby(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            TangleVine_Die__FP4Moby(state->vine);
            self->mode = 4;
            self->flags |= 0x20;
        }
        break;
    case 4:
        LoomBloom_UpdateDamage__FP4Moby(self);
        break;
    }
}
