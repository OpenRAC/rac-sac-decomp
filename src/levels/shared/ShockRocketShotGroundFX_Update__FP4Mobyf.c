/* ShockRocketShotGroundFX_Update__FP4Mobyf -- 1280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the ground effect of a shock rocket shot until its time is over. On four
 * frames out of eight it raises a lightning tree at a random point around the
 * effect, with a flash and a sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 at;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int id[2];
} SOUND_ASSET_HANDLE;

typedef struct LightningTreeConfig {
    int field_00[2];                /* 0x00 */
    MATRIX4 matrix;                 /* 0x08 */
    int field_48[12];               /* 0x48 */
} LightningTreeConfig;

typedef struct FlashConfig {
    float field_00;                 /* 0x00 */
} FlashConfig;

typedef struct Flash {
    float life;                     /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const FlashConfig *config;      /* 0x10 */
} Flash;

typedef struct GroundFXState {
    int field_00;                   /* 0x00 */
    unsigned int frame;             /* 0x04 */
} GroundFXState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    GroundFXState *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern LightningTreeConfig D_L03_003DDA08[4];   /* one tree for each frame that raises one */
extern const VEC3 D_L03_002D8500;               /* where a tree starts, in the space of the effect */
extern int D_L03_00296654;                      /* the particle system of the flash */
extern const FlashConfig D_L03_00296658;
extern SOUND_ASSET_HANDLE D_L03_003DABE0[];
extern const VEC4 G_UpVector;
extern const VEC4 G_LeftVector;

extern int rand(void);
extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby, const LightningTreeConfig *config);
extern Flash *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float range)
{
    return low + range * RandomUnit();
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaledTo(VEC3 *v, const VEC3 *a, float k)
{
    v->x += a->x * k;
    v->y += a->y * k;
    v->z += a->z * k;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float k;

    k = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds the rows of a matrix that looks along one vector. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *at, const VEC4 *up)
{
    Copy4(&m->at, at);
    Cross(&m->left, up, &m->at);
    m->left.w = 0.0f;
    Normalize(&m->left);
    Cross(&m->up, &m->at, &m->left);
    m->up.w = 0.0f;
}

static __inline__ void EmitFlash(int system, const VEC3 *pos, const FlashConfig *config)
{
    int count;
    Flash *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        flash->life = 1.0f;
        flash->pos = *pos;
        flash->config = config;
    }
}

/* Raises one of the lightning trees at a random point around the effect. */
static __inline__ void SpawnTree(Moby *self, unsigned int index)
{
    VEC4 dir;

    dir.w = 0.0f;
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f((VEC3 *)&dir, (VEC3 *)&self->matrix.left, (VEC3 *)&self->matrix.up,
        RandomUnit() * 6.2831855f + -3.1415927f);
    SetLength((VEC3 *)&dir, (VEC3 *)&dir, RandomRange(0.5f, 2.0f));
    BuildBasis(&D_L03_003DDA08[index].matrix, &G_UpVector, &G_LeftVector);
    Copy((VEC3 *)&D_L03_003DDA08[index].matrix.pos, (VEC3 *)&self->matrix.pos);
    AddScaledTo((VEC3 *)&D_L03_003DDA08[index].matrix.pos, (VEC3 *)&dir, 1.0f);
    AddScaledTo((VEC3 *)&D_L03_003DDA08[index].matrix.pos, (VEC3 *)&self->matrix.at, D_L03_002D8500.x);
    AddScaledTo((VEC3 *)&D_L03_003DDA08[index].matrix.pos, (VEC3 *)&self->matrix.up, D_L03_002D8500.y);
    AddScaledTo((VEC3 *)&D_L03_003DDA08[index].matrix.pos, (VEC3 *)&self->matrix.left, D_L03_002D8500.z);
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &D_L03_003DDA08[index]);
    EmitFlash(D_L03_00296654, (VEC3 *)&D_L03_003DDA08[index].matrix.pos, &D_L03_00296658);
}

void ShockRocketShotGroundFX_Update__FP4Mobyf(Moby *self, float dt)
{
    GroundFXState *state;

    self->timer -= dt;
    if (self->timer < 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    state = self->state;
    state->frame = (state->frame + 1) & 7;
    if (state->frame < 4) {
        SpawnTree(self, state->frame);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DABE0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
