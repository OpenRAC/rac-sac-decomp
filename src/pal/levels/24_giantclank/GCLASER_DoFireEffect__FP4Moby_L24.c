/* GCLASER_DoFireEffect__FP4Moby -- 2812 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Darkens the screen by the frames left of the shot of Giant Clank's laser, emits the
 * muzzle, beam and sweeping particles, and draws the two cylinders of the beam.
 * The forward direction is copied twice and the second copy is never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct LaserState {
    char pad_00[0x10];
    float muzzleTime;                       /* 0x10 */
    float beamTime;                         /* 0x14 */
    float sweepTime;                        /* 0x18 */
} LaserState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    LaserState *state;                      /* 0x58 */
    char pad_5C[0x14];
    float framesLeft;                       /* 0x70, counts down by one per update */
} Moby;

/* The look of the emitted particles. */
typedef struct DUST_Config {
    int unk_00[10];                         /* 0x00 */
    unsigned int color;                     /* 0x28 */
    int unk_2C[3];                          /* 0x2C */
} DUST_Config;

typedef struct DUST_ConeEmitter {
    MATRIX3 matrix;                         /* 0x00 */
    VEC3 pos;                               /* 0x24 */
    char pad_30[0xC];
    const DUST_Config *config;              /* 0x3C */
    char pad_40[0xC];
    Moby *parent;                           /* 0x4C */
} DUST_ConeEmitter;

typedef struct Cylinder_Config {
    char pad_00[8];
    float length;                           /* 0x08 */
    char pad_0C[0x1C];
} Cylinder_Config;

/* A tunable emission rate, in particles per frame. */
typedef struct EmitRate {
    float value;                            /* 0x00 */
} EmitRate;

/* The registered particle system: its index in the system table. */
typedef struct ParticleSystemRef {
    int index;                              /* 0x00 */
} ParticleSystemRef;

typedef struct DrawObj {
    char pad_00[0x20];
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct DrawObjManager {
    char pad_00[0x6C08];
    DrawObj obj2D[0x2BC];                   /* 0x6C08 */
    char pad_CE78[0xC024];
    short n3D;                              /* 0x18E9C */
    short n2D;                              /* 0x18E9E */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern const VEC3 G_UpVector;
extern unsigned int g_GCLaser_beamMat;
extern VEC3 D_L24_002213D0[2];
extern VEC3 D_L24_002213E8;
extern VEC3 D_L24_002213F4;
extern ParticleSystemRef D_L24_002214B4;
extern DUST_ConeEmitter D_L24_00221510;
extern DUST_ConeEmitter D_L24_00221560;
extern unsigned int D_L24_002215B0;
extern unsigned int D_L24_002215B4;
extern EmitRate D_L24_002215B8;
extern EmitRate D_L24_002215BC;
extern EmitRate D_L24_002215C0;
extern Cylinder_Config D_L24_002215C8;
extern Cylinder_Config D_L24_002215F0;
extern const DUST_Config D_L24_0025A700;
extern const DUST_Config D_L24_0025A738;
extern const DUST_Config D_L24_0025A770;
extern const DUST_Config D_L24_0025A7A8;

extern int rand(void);
extern float floorf(float x);
extern unsigned int fptoui(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
    float start, float step);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern void Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(unsigned int material, const VEC3 *pos, const VEC3 *axis,
    Cylinder_Config *config, const VEC3 *up);

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

/* A point of the segment between ends[0] and ends[1]. */
static __inline__ void VEC_LerpEnds(VEC3 *out, const VEC3 *ends, float t)
{
    out->x = (ends[1].x - ends[0].x) * t + ends[0].x;
    out->y = (ends[1].y - ends[0].y) * t + ends[0].y;
    out->z = (ends[1].z - ends[0].z) * t + ends[0].z;
}

static __inline__ void PlaceEmitter(DUST_ConeEmitter *emitter, const VEC3 *pos, const DUST_Config *config)
{
    VEC_Copy(&emitter->pos, pos);
    emitter->config = config;
}

/* Black with the given opacity. */
static __inline__ unsigned int ScreenAlpha(float t)
{
    return fptoui(t * 95.0f) << 24;
}

static __inline__ float RandRange(float min, float max)
{
    return rand() * (1.0f / 2147483648.0f) * (max - min) + min;
}

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitOverTime(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

static __inline__ DrawObj *Last2DDrawObj(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

void GCLASER_DoFireEffect__FP4Moby(Moby *self)
{
    LaserState *state;
    VEC3 start;
    VEC3 forward;
    VEC3 direction;
    DUST_Config config;
    float elapsed;
    float offset;
    float t;

    if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, ScreenAlpha(self->framesLeft / 125.0f))) {
        Last2DDrawObj(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
    }

    VEC_Copy(&forward, (VEC3 *)&self->matrix.row[2]);
    VEC_Copy(&direction, (VEC3 *)&self->matrix.row[2]);
    state = self->state;

    D_L24_00221510.parent = self;
    VEC_Set(&D_L24_00221510.matrix.row[2], 0.0f, 0.0f, 1.0f);
    VEC_Set(&D_L24_00221510.matrix.row[1], 0.0f, 1.0f, 0.0f);
    VEC_Set(&D_L24_00221510.matrix.row[0], 1.0f, 0.0f, 0.0f);

    elapsed = 125.0f - self->framesLeft;
    if (elapsed < 12.0f) {
        float length = elapsed / 12.0f * 100.0f;

        D_L24_002215C8.length = length;
        D_L24_002215F0.length = length;
        config = D_L24_0025A700;
        VEC_Copy(&D_L24_00221510.pos, &D_L24_002213E8);
        D_L24_00221510.pos.z += length;
        D_L24_00221510.config = &config;
        EmitOverTime(D_L24_002214B4.index, &D_L24_00221510, &state->muzzleTime, 1.0f);
        config = D_L24_0025A770;
        PlaceEmitter(&D_L24_00221510, &D_L24_002213E8, &config);
        EmitOverTime(D_L24_002214B4.index, &D_L24_00221510, &state->muzzleTime, 1.0f);
    }

    config = D_L24_0025A738;
    PlaceEmitter(&D_L24_00221510, &D_L24_002213E8, &config);
    D_L24_00221510.pos.z += RandRange(0.0f, 50.0f);
    EmitOverTime(D_L24_002214B4.index, &D_L24_00221510, &state->muzzleTime, D_L24_002215B8.value);

    offset = RandRange(0.0f, 50.0f);
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&D_L24_00221560.matrix, &self->matrix);
    config = D_L24_0025A7A8;
    D_L24_00221560.config = &config;
    config.color = COLOR_Lerp__FUiUif(D_L24_002215B0, D_L24_002215B4, offset);
    VEC_Copy(&D_L24_00221560.pos, &D_L24_002213F4);
    VEC_AddScaled(&D_L24_00221560.pos, (VEC3 *)&self->matrix.row[2], offset);
    EmitOverTime(D_L24_002214B4.index, &D_L24_00221560, &state->beamTime, D_L24_002215BC.value);

    config = D_L24_0025A738;
    t = (7 - fptoui(self->framesLeft) % 7) / 14.0f;
    VEC_LerpEnds(&D_L24_00221510.pos, D_L24_002213D0, t);
    D_L24_00221510.pos.z += 8.0f - (t - 0.5f) * (t - 0.5f) * 10.0f * 4.0f;
    config.color = COLOR_Lerp__FUiUif(D_L24_002215B0, D_L24_002215B4, t);
    EmitOverTime(D_L24_002214B4.index, &D_L24_00221510, &state->sweepTime, D_L24_002215C0.value);

    t = 1.0f - t;
    VEC_LerpEnds(&D_L24_00221510.pos, D_L24_002213D0, t);
    D_L24_00221510.pos.z += 8.0f - (t - 0.5f) * (t - 0.5f) * 10.0f * 4.0f;
    config.color = COLOR_Lerp__FUiUif(D_L24_002215B0, D_L24_002215B4, t);
    EmitOverTime(D_L24_002214B4.index, &D_L24_00221510, &state->sweepTime, D_L24_002215C0.value);

    VEC_Copy(&start, &D_L24_002213F4);
    Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(g_GCLaser_beamMat, &start, &forward, &D_L24_002215C8, &G_UpVector);
    Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(g_GCLaser_beamMat, &start, &forward, &D_L24_002215F0, &G_UpVector);
}
