/* electricXplo_Create__FP4Mobyff -- 3712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the two stream materials and the streams of an electric explosion,
 * then emits its flash, glow and smoke sprites between the explosion and the
 * camera and a cone of streaks towards the camera.
 */

#define STREAM_TEXTURE 81

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x68];
    int unk_68;                 /* 0x68 */
    int unk_6C;                 /* 0x6C */
    short unk_70;               /* 0x70 */
    char pad_72[2];
    unsigned short texture0;    /* 0x74 */
    char pad_76[0x0E];
    unsigned short texture1;    /* 0x84 */
    char pad_86[0x1E];
    unsigned char unk_A4;       /* 0xA4 */
    unsigned char unk_A5;       /* 0xA5 */
    char pad_A6[0x52];
} AlphaMaterial;            /* 0xF8 */

typedef struct {
    char pad_00[0x138];
    float unk_138;              /* 0x138 */
    int scroll;                 /* 0x13C */
} ElectricXploVars;

typedef struct {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    ElectricXploVars *params;   /* 0x54 */
    char pad_58[0x18];
    float unk_70;               /* 0x70 */
} Moby;

typedef struct {
    VEC3 pos;                   /* 0x00 */
    VEC3 vel;                   /* 0x0C */
    float size;                 /* 0x18 */
    float unk_1C;               /* 0x1C */
    float life;                 /* 0x20 */
    float fadeTime;             /* 0x24 */
    float fadeRate;             /* 0x28 */
    float cosA;                 /* 0x2C */
    float sinA;                 /* 0x30 */
    float sinStep;              /* 0x34 */
    float cosStep;              /* 0x38 */
    float growth;               /* 0x3C */
    unsigned int color;         /* 0x40 */
    float unk_44;               /* 0x44 */
    float unk_48;               /* 0x48 */
    int unk_4C;                 /* 0x4C */
} SpriteParticle;

typedef struct STREAK_Config STREAK_Config;

typedef struct {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const STREAK_Config *config;    /* 0x24 */
} STREAK_ConeEmitter;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern int g_ParticleTextureHandles[];
extern VEC3 G_ZeroVector;
extern AlphaMaterial D_L03_003DCDE0[2];
extern int D_L03_002954BC;
extern int D_L03_002954C0;
extern int D_L03_002954C4;
extern int D_L03_002954C8;
extern int D_L03_002954CC;
extern int D_L03_002954D0;
extern const STREAK_Config D_L03_002D6EC0;

extern void *memset(void *dst, int value, unsigned int size);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void electricXplo_generateStreamPnts__FP4Moby(Moby *moby);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system,
    const STREAK_ConeEmitter *emitter, int wanted, float age, float step);

static __inline__ const MATRIX4 *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ const MATRIX4 *CamBasis(void)
{
    const MATRIX4 *cam;

    if (CamMatrix() != 0) {
        cam = CamMatrix();
    } else {
        cam = &g_identityMatrix;
    }
    return cam;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add3(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale3(VEC4 *out, const VEC4 *a, float k)
{
    out->x = a->x * k;
    out->y = a->y * k;
    out->z = a->z * k;
}

static __inline__ void AddScaled3(VEC4 *out, const VEC4 *a, const VEC4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ int Normalize3(VEC4 *out, const VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    out->x = v->x * inv;
    out->y = v->y * inv;
    out->z = v->z * inv;
    return 1;
}

/* The cosine and the sine of an angle between -pi and pi. */
static __inline__ void CosSin(float *cosine, float *sine, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

/* A sprite at rest. */
static __inline__ void InitSprite(SpriteParticle *p, const VEC4 *pos, float size,
    float life, float fadeTime, float growth, unsigned int color)
{
    Copy3(&p->pos, (const VEC3 *)pos);
    Copy3(&p->vel, &G_ZeroVector);
    p->size = size;
    p->unk_1C = 0.0f;
    p->life = life;
    p->fadeTime = fadeTime;
    p->growth = growth;
    p->color = color;
    p->unk_44 = 0.0f;
    p->unk_48 = 0.0f;
    p->unk_4C = 0;
    p->fadeRate = 255.0f / fadeTime;
}

/* A random value between low and high. */
static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.6566128730773926e-10f * range + low;
}

/* One puff of smoke, with a glow a step nearer to the camera. */
#define EMIT_SMOKE() \
    { \
        p = PAR_Emit__FPiii(&count, D_L03_002954C4, 1); \
        if (p != 0) { \
            InitSprite(p, &nearPos, 0.4f, 40.0f, 30.0f, 0.075f, 0xFFFF4040); \
            CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f)); \
            CosSin(&p->cosStep, &p->sinStep, 0.1f); \
            if (D_L03_002954C0 >= 0) { \
                int glowCount; \
                Add3(&nearPos, &nearPos, &dir); \
                p = PAR_Emit__FPiii(&glowCount, D_L03_002954C8, 1); \
                if (p != 0) { \
                    InitSprite(p, &farPos, 0.2f, 40.0f, 30.0f, 0.075f, 0xFFFFFFFF); \
                    CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f)); \
                    CosSin(&p->cosStep, &p->sinStep, -0.1f); \
                } \
            } \
        } \
    }

int electricXplo_Create__FP4Mobyff(Moby *moby, float flashSize, float smokeSize)
{
    ElectricXploVars *vars = moby->params;
    const MATRIX4 *cam;
    SpriteParticle *p;
    VEC4 dir;
    VEC4 nearPos;
    VEC4 farPos;

    memset(&D_L03_003DCDE0[0], 0, sizeof(AlphaMaterial));
    D_L03_003DCDE0[0].unk_68 = 6;
    D_L03_003DCDE0[0].unk_6C = 1;
    D_L03_003DCDE0[0].unk_A5 = 0x12;
    D_L03_003DCDE0[0].unk_A4 = 0;
    D_L03_003DCDE0[0].unk_70 = 1;
    D_L03_003DCDE0[0].texture0 = g_ParticleTextureHandles[STREAM_TEXTURE];
    D_L03_003DCDE0[0].texture1 = g_ParticleTextureHandles[STREAM_TEXTURE];
    memset(&D_L03_003DCDE0[1], 0, sizeof(AlphaMaterial));
    D_L03_003DCDE0[1].unk_68 = 6;
    D_L03_003DCDE0[1].unk_6C = 1;
    D_L03_003DCDE0[1].unk_A5 = 0x12;
    D_L03_003DCDE0[1].unk_A4 = 1;
    D_L03_003DCDE0[1].unk_70 = 1;
    D_L03_003DCDE0[1].texture0 = g_ParticleTextureHandles[STREAM_TEXTURE];
    D_L03_003DCDE0[1].texture1 = g_ParticleTextureHandles[STREAM_TEXTURE];
    electricXplo_generateStreamPnts__FP4Moby(moby);
    vars->scroll = 0x800;
    vars->unk_138 = 25.0f;
    moby->unk_70 = 10.0f;
    cam = CamBasis();
    if (D_L03_002954BC >= 0) {
        int count;
        float growth = (flashSize - 0.4f) / 12.0f;

        p = PAR_Emit__FPiii(&count, D_L03_002954BC, 1);
        if (p != 0) {
            Sub3(&dir, &cam->row[3], &moby->pos);
            Scale3(&dir, &dir, 0.1f);
            Add3(&nearPos, &moby->pos, &dir);
            Add3(&farPos, &nearPos, &dir);
            InitSprite(p, &nearPos, 0.4f, 12.0f, 10.0f, growth, 0xFFFF4040);
            CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f));
            CosSin(&p->cosStep, &p->sinStep, 0.1f);
            if (D_L03_002954C0 >= 0) {
                int glowCount;

                p = PAR_Emit__FPiii(&glowCount, D_L03_002954C0, 1);
                if (p != 0) {
                    InitSprite(p, &farPos, 0.2f, 12.0f, 10.0f, growth, 0xFFFFFFFF);
                    CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f));
                    CosSin(&p->cosStep, &p->sinStep, 0.2f);
                }
            }
            EMIT_SMOKE();
            EMIT_SMOKE();
            p = PAR_Emit__FPiii(&count, D_L03_002954CC, 1);
            if (p != 0) {
                InitSprite(p, &farPos, smokeSize * 1.9f + 0.1f, 40.0f, 30.0f, 0.05f, 0xFFFFFFFF);
                CosSin(&p->cosA, &p->sinA, RandRange(-3.1415927410125732f, 3.1415927410125732f));
                CosSin(&p->cosStep, &p->sinStep, 0.1f);
            }
        }
    }
    if (D_L03_002954D0 >= 0) {
        STREAK_ConeEmitter emitter;

        Sub3(&dir, &cam->row[3], &moby->pos);
        Normalize3(&dir, &dir);
        AddScaled3(&nearPos, &moby->pos, &dir, 0.2f);
        Copy3(&emitter.center, (const VEC3 *)&nearPos);
        emitter.radius0 = 0.5f;
        emitter.radius1 = 0.55f;
        Copy3(&emitter.axis, (const VEC3 *)&dir);
        emitter.minCosine = 0.1f;
        emitter.config = &D_L03_002D6EC0;
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_002954D0, &emitter, 20, 0.0f, 0.0f);
    }
    return 1;
}
