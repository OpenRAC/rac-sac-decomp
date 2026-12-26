/* PostAnimCallback__24Tyranoid_SuperRollAttackP4Moby -- 1184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the tyranoid rolls: draws the flickering energy sphere turned to the
 * camera, then emits streaks at the start of the roll and dust later on.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct UV {
    float u, v;
} UV;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct Moby {
    VEC4 left;    /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} Moby;

typedef struct RollData {
    char pad_00[0x24];
    unsigned char phase; /* 0x24 */
    char pad_25[3];
    float time;      /* 0x28 */
    float dustCount; /* 0x2C */
} RollData;

typedef struct Tyranoid {
    char pad_00[0xC];
    RollData *roll; /* 0x0C */
} Tyranoid;

typedef struct Tyranoid_SuperRollAttack {
    int unk_00;
    Tyranoid *owner; /* 0x04 */
} Tyranoid_SuperRollAttack;

typedef struct STREAK_SphereEmitter {
    VEC3 pos; /* 0x00 */
} STREAK_SphereEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 pos; /* 0x00 */
} DUST_SphereEmitter;

typedef struct DRAW_VertexUVColorPos DRAW_VertexUVColorPos;

extern const VEC3 D_L03_002D6170;
extern const UV D_L03_002D0A00;
extern DRAW_VertexUVColorPos *D_L03_002951D4;
extern u32 g_aTyranoid_SuperRoll_FresnelVertCount;
extern int g_aTyranoid_SuperRoll_SphereDrawMaterial;
extern STREAK_SphereEmitter D_L03_00295218;
extern int D_L03_002951E0;
extern DUST_SphereEmitter D_L03_00295238;
extern int D_L03_00295230;
extern const MATRIX43 g_identityMatrix43;
extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
struct DrawObj;
extern struct DrawObj *DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const DRAW_VertexUVColorPos *vertices, u32 count, const MATRIX43 *matrix, const UV *offset, const UV *scale,
    u32 color, u32 material, int cullMode);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int id, const STREAK_SphereEmitter *emitter, int count,
                                                        float start, float step);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int id, const DUST_SphereEmitter *emitter, int count,
                                                      float start, float step);

static __inline__ float Rand01(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ void SetPos(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ const VEC4 *CameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? g_cam_worldMat : 0;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.53674316e-07f)) {
        float inv = 1.0f / sqrtf(lenSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void LookAlong(MATRIX43 *matrix, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&matrix->row[0], &matrix->row[1], forward);
}

static __inline__ void EmitDust(int id, const DUST_SphereEmitter *emitter, float *remainder, float amount)
{
    float step = amount != 0.0f ? 1.0f / amount : 0.0f;
    float previous = *remainder;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(id, emitter, (int)whole, (1.0f - previous) * step, step);
        *remainder = total - whole;
    } else {
        *remainder = total;
    }
}

void PostAnimCallback__24Tyranoid_SuperRollAttackP4Moby(Tyranoid_SuperRollAttack *self, Moby *moby)
{
    RollData *roll = self->owner->roll;

    if (roll->phase == 2) {
        UV offset = {Rand01(), Rand01()};
        UV scale = D_L03_002D0A00;
        MATRIX43 matrix = g_identityMatrix43;
        VEC3 toCamera;

        SetPos(&matrix.row[3], &moby->pos);
        AddScaled(&matrix.row[3], &moby->up, D_L03_002D6170.x);
        AddScaled(&matrix.row[3], &moby->forward, D_L03_002D6170.y);
        AddScaled(&matrix.row[3], &moby->left, D_L03_002D6170.z);
        Subtract(&toCamera, &CameraMatrix()[3], &moby->pos);
        Normalize(&toCamera);
        LookAlong(&matrix, &toCamera);
        Scale(&matrix.row[0], &matrix.row[0], 0.8f);
        Scale(&matrix.row[1], &matrix.row[1], 0.8f);
        Scale(&matrix.row[2], &toCamera, 0.8f);
        DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
            D_L03_002951D4, g_aTyranoid_SuperRoll_FresnelVertCount, &matrix, &offset, &scale, 0xFFFFFFFF,
            g_aTyranoid_SuperRoll_SphereDrawMaterial, 2);

        if (roll->time < 0.25f) {
            D_L03_00295218.pos.x = matrix.row[3].x;
            D_L03_00295218.pos.y = matrix.row[3].y;
            D_L03_00295218.pos.z = matrix.row[3].z;
            EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L03_002951E0, &D_L03_00295218, 5, 0.0f, 0.0f);
        } else {
            SetPos(&D_L03_00295238.pos, &moby->pos);
            EmitDust(D_L03_00295230, &D_L03_00295238, &roll->dustCount, 2.0f);
        }
    }
}
