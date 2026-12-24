/* BlasterShot_Explosion__FP4MobyPC4VEC3 -- 1368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the hit of a blaster shot: two bursts of sparks towards the camera, in the
 * colours of the weapon level, and for some levels a rotating flash. The camera's
 * update flag is tested twice when its matrix is fetched, as in the retail.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct BlasterShotContent {
    char pad_00[0x20];
    unsigned int level;             /* 0x20 */
    char pad_24[4];
    unsigned char fromPlayer;       /* 0x28 */
} BlasterShotContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    BlasterShotContent *content;    /* 0x58 */
} Moby;

/* Look of the shot per weapon level. */
typedef struct BlasterShotLook {
    char pad_00[0x28];
    float sparkWidth;               /* 0x28 */
    unsigned int sparkColor;        /* 0x2C */
    float ringWidth;                /* 0x30 */
    unsigned int ringColor;         /* 0x34 */
    unsigned int flashColor;        /* 0x38 */
    float flashSize;                /* 0x3C */
    float flashGrow;                /* 0x40 */
    int hasFlash;                   /* 0x44 */
} BlasterShotLook;

typedef struct SparkConfig {
    float width0;                   /* 0x00 */
    float width1;                   /* 0x04 */
    char pad_08[0x1C];
    unsigned int color;             /* 0x24 */
} SparkConfig;

typedef struct SparkSprite_FasterConeEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const SparkConfig *config;      /* 0x24 */
} SparkSprite_FasterConeEmitter;

typedef struct FlashParticle {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    float size;                     /* 0x18 */
    float age;                      /* 0x1C */
    float unk_20;                   /* 0x20 */
    float life;                     /* 0x24 */
    float fade;                     /* 0x28 */
    float cosine;                   /* 0x2C */
    float sine;                     /* 0x30 */
    float turnSine;                 /* 0x34 */
    float turnCosine;               /* 0x38 */
    float grow;                     /* 0x3C */
    unsigned int color;             /* 0x40 */
    float unk_44;                   /* 0x44 */
    float unk_48;                   /* 0x48 */
    int unk_4C;                     /* 0x4C */
} FlashParticle;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_ZeroVector;
extern const BlasterShotLook D_L03_002D6638[];
extern SparkConfig D_L03_002952A8;
extern SparkConfig D_L03_002952D0;
extern int D_L03_0029526C;
extern int D_L03_00295270;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff(int system,
    const SparkSprite_FasterConeEmitter *emitter, int count, float age, float step);
extern FlashParticle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ const MATRIX4 *CamMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ const MATRIX4 *CamMatrixOrIdentity(void)
{
    return CamMatrix() ? CamMatrix() : &g_identityMatrix;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    Scale(out, scale, v);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    Scale(out, scale, v);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = SinFromCos(angle, c);

    *sine = s;
    *cosine = c;
}

static __inline__ void InitFlash(FlashParticle *p, const VEC3 *pos, const VEC3 *velocity,
    float size, float unk_20, float life, float grow, unsigned int color)
{
    Copy(&p->pos, pos);
    Copy(&p->velocity, velocity);
    p->size = size;
    p->unk_20 = unk_20;
    p->life = life;
    p->grow = grow;
    p->age = 0.0f;
    p->color = color;
    p->unk_44 = 0.0f;
    p->unk_48 = 0.0f;
    p->unk_4C = 0;
    p->fade = (color >> 24) / p->life;
    SinCos(RandomRange(-3.14159274f, 3.14159274f), &p->sine, &p->cosine);
    SinCos(0.1f, &p->turnSine, &p->turnCosine);
}

void BlasterShot_Explosion__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos)
{
    SparkSprite_FasterConeEmitter emitter;
    VEC3 toCam;
    VEC3 offset;
    VEC3 place;
    int count;
    int sparks;
    BlasterShotContent *shot;

    Subtract(&toCam, (const VEC3 *)&CamMatrixOrIdentity()->row[3], pos);
    shot = self->content;
    SetLength(&offset, &toCam, 0.1f);
    Add(&place, pos, &offset);
    toCam.y += 0.5f;
    Normalize(&emitter.axis, &toCam);
    Copy(&emitter.center, &place);
    emitter.radius0 = 0.2f;
    emitter.radius1 = 1.0f;
    emitter.minCosine = 0.0f;
    D_L03_002952A8.width1 = D_L03_002D6638[shot->level].sparkWidth;
    D_L03_002952A8.color = D_L03_002D6638[shot->level].sparkColor;
    emitter.config = &D_L03_002952A8;
    sparks = shot->fromPlayer && shot->level >= 3 ? 12 : 20;
    EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff(D_L03_0029526C, &emitter,
        sparks, 0.0f, 0.0f);

    emitter.radius0 = 0.1f;
    emitter.radius1 = 0.4f;
    emitter.minCosine = 0.0f;
    D_L03_002952D0.width1 = D_L03_002D6638[shot->level].ringWidth;
    D_L03_002952D0.color = D_L03_002D6638[shot->level].ringColor;
    emitter.config = &D_L03_002952D0;
    sparks = shot->fromPlayer && shot->level >= 3 ? 5 : 7;
    EmitParticles__FiPC29SparkSprite_FasterConeEmitteriff(D_L03_0029526C, &emitter,
        sparks, 0.0f, 0.0f);

    if (D_L03_002D6638[shot->level].hasFlash) {
        FlashParticle *p = PAR_Emit__FPiii(&count, D_L03_00295270, 1);

        if (p != 0) {
            Scale(&offset, 0.25f, &toCam);
            Add(&place, (const VEC3 *)&self->pos, &offset);
            InitFlash(p, &place, &G_ZeroVector, D_L03_002D6638[shot->level].flashSize,
                10.0f, 5.0f, D_L03_002D6638[shot->level].flashGrow,
                D_L03_002D6638[shot->level].flashColor);
        }
    }
}
