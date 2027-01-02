/* Mine_UpdateWaitEffects__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits a glow particle on a waiting mine, more often the longer it has waited.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x2C];
    unsigned int glowTimer; /* 0x2C */
    char pad_30[0x44 - 0x30];
    float startFrame;       /* 0x44 */
} MineState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    MineState *state;       /* 0x58 */
} Moby;

typedef struct {
    float life;             /* 0x00 */
    VEC3 pos;               /* 0x04 */
    void *config;           /* 0x10 */
} MineGlowParticle;

extern unsigned int g_frameCount;
extern int D_L03_00295D38;
extern char D_L03_00295D40[];

extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void EmitGlow(Moby *self, int system, void *config)
{
    int count;
    MineGlowParticle *particle = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        particle->life = 1.0f;
        particle->pos = self->pos;
        particle->config = config;
    }
}

void Mine_UpdateWaitEffects__FP4Moby(Moby *self)
{
    MineState *state = self->state;

    if (GADGET_IsTransformed__FUi(9)) {
        float age = ((float)g_frameCount - state->startFrame) * (1.0f / 25.0f);
        float maxAge = 10.0f;
        unsigned int period = (int)(*Min(&age, &maxAge) * 0.1f * -58.0f) + 60;

        state->glowTimer++;
        if (state->glowTimer >= period) {
            EmitGlow(self, D_L03_00295D38, D_L03_00295D40);
            state->glowTimer = 0;
        }
    }
}
