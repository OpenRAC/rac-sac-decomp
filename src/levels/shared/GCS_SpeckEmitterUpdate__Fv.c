/* GCS_SpeckEmitterUpdate__Fv -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits streak particles in a box. Builds the emitter record from the difference
 * and the sum of two vectors and two table pointers. The rate is the length of
 * the vector D_L24_003A2ED8 times a factor from the game state; it is added to
 * the timer D_L24_003A2EE4. When whole particles are due they are emitted in
 * one call, with the age of the first one and the step between them, and the
 * remainder is kept.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F76F8.c.
 */

typedef struct {
    char pad_00[0x2C];
    int emitter;                 /* 0x2C */
    char pad_30[0x44070 - 0x30];
    float field_44070;           /* 0x44070 */
} GcsState;

typedef struct {
    float diff[3];
    float sum[3];
    void *p;
    void *q;
} Args;

extern GcsState g_gcs;
extern float D_L24_003A2ED8[3];
extern float D_L24_003A2EE4;
extern float D_L24_0025AA58[3];
extern float D_L24_0025AA68[3];
extern char D_L24_003A30A8[];
extern char D_L24_00221620[];
extern float sqrtf(float x);
extern float floorf(float x);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int h, Args *a, int n, float f, float g);

static __inline__ void Emit(int h, Args *a, float rate, float *timer)
{
    float inv;
    float frac;
    float t;
    float fl;

    inv = rate != 0.0f ? 1.0f / rate : 0.0f;
    frac = *timer;
    t = frac + rate;
    fl = floorf(t);
    if (fl > 0.0f) {
        EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(h, a, (int)fl, (1.0f - frac) * inv, inv);
        *timer = t - fl;
    } else {
        *timer = t;
    }
}

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void GCS_SpeckEmitterUpdate__Fv(void)
{
    Args v;
    char *p = D_L24_003A30A8;
    float len;
    float scale;
    int h;

    len = sqrtf(Dot3(D_L24_003A2ED8, D_L24_003A2ED8));
    h = g_gcs.emitter;
    scale = (g_gcs.field_44070 * 99.0f + 1.0f) * len * 5.0f;
    Sub3(v.diff, D_L24_0025AA58, D_L24_0025AA68);
    Add3(v.sum, D_L24_0025AA58, D_L24_0025AA68);
    v.p = p;
    v.q = D_L24_00221620;
    Emit(h, &v, scale, &D_L24_003A2EE4);
}
