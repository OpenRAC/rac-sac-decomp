/* RoboRatchetCrossbowShot_DrawStaticSphereEffect__FP4Mobyf -- 1928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the blast sphere of a crossbow shot of the Ratchet robot: a plain inner sphere and an outer one that is
 * turned towards the camera and fades towards its middle, in four textured passes that scroll over them. Before
 * that it hurts the player, once, when he is inside the blast, and damages the crates of the arena that the blast
 * reaches. The part of the distance outside the sphere that sets the fade is worked out twice, once for each
 * factor of its square.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX43 { VEC3 right, up, at, pos; } MATRIX43;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;
typedef struct UV { float u, v; } UV;
typedef struct DrawObj DrawObj;
typedef struct DRAW_VertexUVPos DRAW_VertexUVPos;
typedef struct DRAW_VertexUVColorPos DRAW_VertexUVColorPos;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damageHandler)(Moby *moby, int type, int strength, float damage, const VEC4 *pos,
                          const VEC4 *direction, Moby *source); /* 0x20 */
} MobyType;

typedef struct CrossbowShotState {
    VEC3 pos;                       /* 0x000 */
    float radius;                   /* 0x00C */
    char pad_010[0x160];
    UV scroll[4];                   /* 0x170 */
    float alpha;                    /* 0x190 */
    unsigned char linesActive;      /* 0x194 */
    unsigned char canHit;           /* 0x195 */
} CrossbowShotState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    CrossbowShotState *state;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

/* One of the two spheres of the blast. */
typedef struct Sphere {
    void *vertices;                 /* 0x00 */
    unsigned int count;             /* 0x04 */
    MATRIX43 matrix;                /* 0x08 */
} Sphere;

/* One textured pass over a sphere. */
typedef struct SpherePass {
    UV speed;                       /* 0x00 */
    UV scale;                       /* 0x08 */
    unsigned int color;             /* 0x10 */
    unsigned char texture;          /* 0x14 */
    unsigned char sphere;           /* 0x15 */
} SpherePass;

extern Moby *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const SpherePass D_L30_002998E0[4];
extern unsigned int D_L30_0039E5F0[];

extern float sqrtf(float x);
extern int DRAW_GetSphereVertexCount__Fii(int rows, int columns);
extern char *_DRAW_AllocateVertex__FUi15DRAW_VertFormat(unsigned int count, int format);
extern void FinalBossFightController_DamageClankVOUpdate__Fv(void);
extern int FinalBossFightController_GetCrateList__Fv(void);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int enemy, unsigned int attack, VEC4 *pos, VEC4 *direction, Moby *source);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *up, const VEC3 *forward, const VEC4 *upHint, const VEC4 *rightHint);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(DRAW_VertexUVPos *vertices, int count, int rows, int columns, float from, float to);
extern void DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(DRAW_VertexUVColorPos *vertices, int count, int rows, int columns, float from, float to, float power);
extern DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cullMode);
extern DrawObj *DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(const DRAW_VertexUVColorPos *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cullMode);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Distance(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

#define SQUARE(x) ((x) * (x))
#define MIN(x, y) ({ float first = (x); float second = (y); *Min(&first, &second); })

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

/* The flat direction of a vector, or the fallback when there is none. */
static __inline__ void NormalizeFlatOr(VEC3 *out, const VEC3 *v, const VEC4 *fallback)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 9.53674316e-07f) {
        out->x = fallback->x;
        out->z = fallback->z;
    } else {
        float inverse = 1.0f / Sqrt(square);

        out->x = inverse * v->x;
        out->z = inverse * v->z;
    }
}

/* How sharply the outer sphere fades towards its middle: more so the further the player is outside. */
static __inline__ float GetFresnelPower(float distance, const float *radius)
{
    if (distance < *radius)
        return 1.01f;
    return Lerp(1.01f, 4.0f, SQUARE(MIN((distance - *radius) / 10.0f, 1.0f)));
}

/* Turns a matrix so that it looks along a direction. */
static __inline__ void LookAlong(MATRIX43 *m, const VEC3 *direction, const MATRIX4 *reference)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->right, &m->up, direction, &reference->up, &reference->right);
    Copy(&m->at, direction);
}

/* Turns the horizontal part of a vector round. */
static __inline__ void NegateFlat(VEC3 *v)
{
    v->x = -v->x;
    v->z = -v->z;
}

/* Multiplies the alpha byte of a color. */
static __inline__ unsigned int FadeColor(unsigned int color, float alpha)
{
    unsigned int a = (color >> 24) & 0xFF;

    a = (unsigned int)(a * alpha);
    color = (color & 0xFFFFFF) | (a << 24);
    return color;
}

void RoboRatchetCrossbowShot_DrawStaticSphereEffect__FP4Mobyf(Moby *self, float alpha)
{
    Sphere spheres[2];
    VEC3 toCamera;
    VEC3 direction;
    CrossbowShotState *state = self->state;
    int count = DRAW_GetSphereVertexCount__Fii(20, 20);
    DRAW_VertexUVColorPos *outer;
    DRAW_VertexUVPos *inner;
    Moby **crates;
    const MATRIX4 *camera;
    unsigned int j;
    MATRIX43 *outerMatrix;
    MATRIX43 *innerMatrix;
    float distance;
    float power;
    float radius;
    int i;

    outer = (DRAW_VertexUVColorPos *)_DRAW_AllocateVertex__FUi15DRAW_VertFormat(count, 10);
    if (outer == 0)
        return;
    inner = (DRAW_VertexUVPos *)_DRAW_AllocateVertex__FUi15DRAW_VertFormat(count, 9);
    if (inner == 0)
        return;
    distance = Distance(&self->matrix.pos, &g_pActivePlayer->matrix.pos);
    if (state->canHit && distance <= state->radius) {
        state->canHit = 0;
        FinalBossFightController_DamageClankVOUpdate__Fv();
        ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(0, 0x8FC03FBE, 0x1F5C930F, &self->matrix.pos, 0, self);
    }
    crates = (Moby **)FinalBossFightController_GetCrateList__Fv();
    for (i = 0; i < 4; i++) {
        Moby *crate = crates[i];

        if ((crate->flags & 7) == 1 && Distance(&self->matrix.pos, &crate->matrix.pos) <= state->radius)
            crate->type->damageHandler(crate, 0x11, 1, 1.0f, &self->matrix.pos, &self->matrix.forward, self);
    }
    power = GetFresnelPower(distance, &state->radius);
    spheres[1].vertices = outer;
    spheres[1].count = count;
    spheres[0].vertices = inner;
    spheres[0].count = count;
    radius = state->radius;
    camera = GetCameraMatrix();
    Subtract(&toCamera, &self->matrix.pos, &camera->pos);
    NormalizeFlatOr(&direction, &toCamera, &camera->forward);
    NegateFlat(&direction);
    direction.x *= 0.984807730f;
    direction.y = -0.173648179f;
    direction.z *= 0.984807730f;
    outerMatrix = &spheres[1].matrix;
    LookAlong(outerMatrix, &direction, camera);
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(outerMatrix, 0, outerMatrix, radius, radius, radius);
    Copy(&outerMatrix->pos, (const VEC3 *)&self->matrix.pos);
    innerMatrix = &spheres[0].matrix;
    Scale(&innerMatrix->right, &G_LeftVector, radius);
    Scale(&innerMatrix->at, &G_UpVector, radius);
    Scale(&innerMatrix->up, &G_AtVector, radius);
    Copy(&innerMatrix->pos, (const VEC3 *)&self->matrix.pos);
    DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(inner, spheres[0].count, 20, 20, 0.0f, 3.14159265f);
    DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(outer, spheres[1].count, 20, 20, 0.0f, 3.14159265f, power);
    for (j = 0; j < 4; j++) {
        const SpherePass *pass = &D_L30_002998E0[j];
        unsigned int material = D_L30_0039E5F0[pass->texture];
        const Sphere *sphere = &spheres[pass->sphere];
        unsigned int color;

        state->scroll[j].u += D_L30_002998E0[j].speed.u;
        state->scroll[j].v += D_L30_002998E0[j].speed.v;
        color = pass->color;
        color = FadeColor(color, alpha);
        switch (pass->sphere) {
        case 0:
            DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode((const DRAW_VertexUVPos *)sphere->vertices, sphere->count, &sphere->matrix, &state->scroll[j], &pass->scale, color, material, 2);
            break;
        case 1:
            DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode((const DRAW_VertexUVColorPos *)sphere->vertices, sphere->count, &sphere->matrix, &state->scroll[j], &pass->scale, color, material, 2);
            break;
        }
    }
}
