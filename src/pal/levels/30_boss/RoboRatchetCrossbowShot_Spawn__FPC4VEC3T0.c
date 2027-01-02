/* RoboRatchetCrossbowShot_Spawn__FPC4VEC3T0 -- 2216 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a crossbow shot between two points: turns it along its path, plays
 * its sound, emits the muzzle flares and starts its two groups of lines.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SoundHandle {
    unsigned int value;
} SoundHandle;

typedef struct ShotRandom {
    float a;
    float b;
} ShotRandom;

typedef struct RoboRatchetCrossbowShotState {
    char pad_00[0x10];
    VEC3 start;                     /* 0x10 */
    char pad_1C[0x7C - 0x1C];
    char lines_a[0xDC - 0x7C];      /* 0x7C: first line group */
    char lines_b[0x13C - 0xDC];     /* 0xDC: second line group */
    char light[0x170 - 0x13C];      /* 0x13C: blinking light */
    ShotRandom random[4];           /* 0x170 */
    char pad_190[4];
    unsigned char active;           /* 0x194 */
    unsigned char unk_195;          /* 0x195 */
    char pad_196[2];
    float unk_198;                  /* 0x198 */
} RoboRatchetCrossbowShotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    RoboRatchetCrossbowShotState *state;    /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
    char pad_74[3];
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct FlareParticle {
    VEC3 pos;                       /* 0x00 */
    VEC3 vel;                       /* 0x0C */
    float size;                     /* 0x18 */
    float unk_1C;                   /* 0x1C */
    float unk_20;                   /* 0x20 */
    float life;                     /* 0x24 */
    float alphaStep;                /* 0x28 */
    float angleCos;                 /* 0x2C */
    float angleSin;                 /* 0x30 */
    float spinSin;                  /* 0x34 */
    float spinCos;                  /* 0x38 */
    float unk_3C;                   /* 0x3C */
    unsigned int color;             /* 0x40 */
    float unk_44;                   /* 0x44 */
    float unk_48;                   /* 0x48 */
    int unk_4C;                     /* 0x4C */
} FlareParticle;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol,
    float pitch, int b, float dist, unsigned char c, int d);
extern FlareParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void RoboRatchetCrossbowShot_InitBlinkingLight__FP13BlinkingLightP4Moby(void *light, Moby *moby);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(void *lines, int system, const VEC3 *from,
    const VEC3 *to, const void *params);
extern void Line_SetColor__FP10Line_GroupUi(void *lines, unsigned int color);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

extern VEC3 G_ZeroVector;
extern int g_ParticleTextureHandles[];
extern unsigned int g_crossbowDart_glowMaterial;
extern unsigned int g_crossbowDart_glowMaterial2;
extern SoundHandle D_L30_0039E5D0;
extern int D_L30_0025DF54;
extern int D_L30_0025DF58;
extern int D_L30_0025DF5C;
extern int D_L30_0025DF60;
extern char D_L30_002998A0[];
extern char D_L30_002998B8[];

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Makes the vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (lengthSq < 0.00000095367432f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ void SetForward(MATRIX4 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&m->row[0], (VEC3 *)&m->row[1], forward);
    CopyVec3((VEC3 *)&m->row[2], forward);
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

/* Turns a raw random number into a fraction of one. */
static __inline__ float ToUnit(int roll)
{
    float scale = 1.0f / 2147483648.0f;

    return roll * scale;
}

static __inline__ float RandomUnit(void)
{
    return ToUnit(rand());
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return RandomUnit() * range + min;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ float StepTo(float range, float time)
{
    return range / time;
}

static __inline__ void InitFlare(FlareParticle *p, const VEC3 *pos, const VEC3 *vel, float size, float unk_20,
    float life, unsigned int color, float spin)
{
    CopyVec3(&p->pos, pos);
    CopyVec3(&p->vel, vel);
    p->size = size;
    p->unk_1C = 0.0f;
    p->unk_20 = unk_20;
    p->life = life;
    p->unk_3C = 0.0f;
    p->color = color;
    p->unk_44 = 0.0f;
    p->unk_48 = 0.0f;
    p->unk_4C = 0;
    p->alphaStep = StepTo(255.0f, life);
    SinCos(RandomRange(-3.1415927f, 3.1415927f), &p->angleSin, &p->angleCos);
    SinCos(spin, &p->spinSin, &p->spinCos);
}

Moby *RoboRatchetCrossbowShot_Spawn__FPC4VEC3T0(const VEC3 *start, const VEC3 *end)
{
    Moby *moby;
    RoboRatchetCrossbowShotState *state;
    VEC3 dir;
    VEC3 pos;
    VEC4 flarePos;
    float length;
    FlareParticle *flare;
    int count;
    unsigned int i;

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x1F5C930F, 0x1F5C930F, 0, 0);
    if (moby == 0) {
        return 0;
    }

    Subtract(&dir, end, start);
    length = Normalize(&dir);
    SetForward(&moby->matrix, &dir);
    AddScaled(&pos, start, &dir, length - -0.2f);
    SetPoint(&moby->matrix.row[3], &pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L30_0039E5D0, 1.0f, 1.0f, 1, 1.0f, 0, 0);

    state = moby->state;
    state->unk_198 = 100.0f;
    moby->updateDistance = 100;
    for (i = 0; i < 4; i++) {
        state->random[i].a = RandomUnit();
        state->random[i].b = RandomUnit();
    }
    CopyVec3(&state->start, start);
    moby->mode = 0;
    moby->timer = 25.0f;
    RoboRatchetCrossbowShot_InitBlinkingLight__FP13BlinkingLightP4Moby(state->light, moby);

    CopyVec3((VEC3 *)&flarePos, &state->start);
    flarePos.w = 0.0f;
    flare = PAR_Emit__FPiii(&count, D_L30_0025DF5C, 1);
    if (flare != 0) {
        InitFlare(flare, (VEC3 *)&flarePos, &G_ZeroVector, 1.5f, 8.0f, 6.0f, 0xFF2040FF, 0.0f);
    }
    {
        float size = 1.0f;
        float unk_20 = 8.0f;
        float life = 6.0f;

        for (i = 0; i < 2; i++) {
            flare = PAR_Emit__FPiii(&count, D_L30_0025DF60, 1);
            if (flare != 0) {
                InitFlare(flare, (VEC3 *)&flarePos, &G_ZeroVector, size, unk_20, life, 0xFF2040FF, 0.0f);
            }
        }
    }
    flare = PAR_Emit__FPiii(&count, D_L30_0025DF5C, 1);
    if (flare != 0) {
        InitFlare(flare, (VEC3 *)&flarePos, &G_ZeroVector, 0.5f, 8.0f, 6.0f, 0xFF80C0FF, 0.0f);
    }

    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(state->lines_a, D_L30_0025DF54, &state->start,
        (VEC3 *)&moby->matrix.row[3], D_L30_002998A0);
    Line_SetColor__FP10Line_GroupUi(state->lines_a, 0xFFFF2254);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(state->lines_b, D_L30_0025DF58, &state->start,
        (VEC3 *)&moby->matrix.row[3], D_L30_002998B8);
    Line_SetColor__FP10Line_GroupUi(state->lines_b, 0xFFFF2254);

    g_crossbowDart_glowMaterial = DRAW_SetMaterialTexHandle__FUii(g_crossbowDart_glowMaterial,
        g_ParticleTextureHandles[289]);
    g_crossbowDart_glowMaterial2 = DRAW_SetMaterialTexHandle__FUii(g_crossbowDart_glowMaterial2,
        g_ParticleTextureHandles[27]);
    state->active = 1;
    state->unk_195 = 1;
    return moby;
}
