/* Lvl01GuardProp_PostAnimCallback__FP4Moby -- 1472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the torch of a guard after its pose is computed. The light starts at the guard's hand and
 * points at the ground in front of the guard; it is drawn as flickering cards that face the
 * camera and as a cone. While the guard plays one of its first four special animations it is
 * darkened and its torch goes out.
 *
 * The retail code also runs the whole drawing twice in a loop, although nothing depends on the
 * round, and adds a base of zero to the opacity of the light. The camera matrix getter is evaluated
 * twice, once for the null test and once for the value, so the update flag is tested twice. The
 * position of the light is stored after each of its three steps, and the first two are overwritten
 * before a read. The x and z of the point on the ground are stored and never read back.
 */

typedef unsigned int u32;
typedef struct { unsigned char c[4]; } APERGBA;

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 left;                              /* 0x00 */
    VEC3 up;                                /* 0x0C */
    VEC3 forward;                           /* 0x18 */
    VEC3 pos;                               /* 0x24 */
} MATRIX43;

typedef struct Spotlight Spotlight;

typedef struct SpotlightParams {
    float tangent;                          /* 0x00 */
} SpotlightParams;

typedef struct GuardParams {
    unsigned char hasLight;                 /* 0x00 */
} GuardParams;

typedef struct GuardState {
    Spotlight *light;                       /* 0x00 */
} GuardState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    GuardParams *params;                    /* 0x54 */
    GuardState *state;                      /* 0x58 */
    char pad_5C[0x10];
    u32 color;                              /* 0x6C */
} Moby;

typedef struct FloatRange {
    float min;                              /* 0x00 */
    float max;                              /* 0x04 */
} FloatRange;

typedef struct DrawObj {
    void *verts;                        /* 0x00 */
    void *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    void *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    void *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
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
    char pad_00[8];
    DrawObj obj3D[0x109];                   /* 0x0008 */
    char pad_254C[0xCF00];
    short n3D;                              /* 0xF44C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern const VEC3 D_L02_002498E0;
extern const FloatRange D_L02_002498F0;
extern const SpotlightParams D_L02_00212098;
extern const int D_L02_00247B28;
extern int D_L02_002C1B20;
extern float D_L02_003471A0;
extern int D_L02_003471A4;
extern int rand(void);
extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern Spotlight *Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const MATRIX43 *matrix, const SpotlightParams *params);
extern void Spotlight_Destroy__FP9Spotlight(Spotlight *light);
extern void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(Spotlight *light, const MATRIX43 *matrix);
extern MATRIX43 *Spotlight_GetMatrix__FP9Spotlight(Spotlight *light);
extern float Spotlight_GetLength__FP9Spotlight(Spotlight *light);
extern const SpotlightParams *Spotlight_GetParams__FP9Spotlight(Spotlight *light);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

extern DrawObj *DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int unused);
extern DrawObj *DRAW_DrawCone__FifPC8MATRIX43UiUifb(int segments, float radius, const MATRIX43 *matrix, unsigned int color, unsigned int material, float length, int centered);
extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int segments, float radius, const MATRIX43 *matrix, unsigned int color, unsigned int material, float length, int centered, int cameraInside, int blend);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *direction, float scale)
{
    out->x = a->x + direction->x * scale;
    out->y = a->y + direction->y * scale;
    out->z = a->z + direction->z * scale;
}

/* Brings a point from the space of a matrix into the world. */
static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&m->pos, &m->left, v->x);
    AddScaled(out, out, &m->up, v->y);
    AddScaled(out, out, &m->forward, v->z);
}

/* The point on the ground at a distance ahead of another one. */
static __inline__ void PointAhead(VEC3 *out, const VEC3 *a, const VEC4 *direction, float distance)
{
    out->x = a->x + direction->x * distance;
    out->y = 0.0f;
    out->z = a->z + direction->z * distance;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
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

/* Completes the axes of a matrix whose forward axis is set. */
static __inline__ void LookAt(MATRIX43 *m)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->left, &m->up, &m->forward);
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float Dot(const VEC4 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float CrossY(const VEC4 *a, const VEC4 *b)
{
    return a->z * b->x - a->x * b->z;
}

static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

/* A whole number between a base and the base plus a range. */
static __inline__ unsigned int Brighten(unsigned char base, int range, float t)
{
    return (int)(range * t) + base;
}

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(const FloatRange *range)
{
    float min = range->min;
    float width = range->max - min;

    return min + width * RandomFloat();
}

static __inline__ DrawObj *GetLast3D(DrawObjManager *mgr)
{
    return mgr->n3D > 0 ? &mgr->obj3D[mgr->n3D - 1] : &mgr->obj3D[0];
}

static __inline__ void SetColor(APERGBA *c, unsigned int v)
{
    c->c[0] = v;
    c->c[1] = v >> 8;
    c->c[2] = v >> 16;
    c->c[3] = v >> 24;
}

static __inline__ void SetObjColor(DrawObj *obj, unsigned int color)
{
    obj->flags.colored = 1;
    SetColor(&obj->color, color);
}

static __inline__ float Min(float a, float b)
{
    return a < b ? a : b;
}

void Lvl01GuardProp_PostAnimCallback__FP4Moby(Moby *self)
{
    GuardParams *params = self->params;
    GuardState *state = self->state;
    unsigned int anim = MOBY_GetMobyAnim__FPC4Moby(self);

    if (anim >= 1 && anim <= 4) {
        self->color = 0xFF191919;
        if (state->light != 0) {
            Spotlight_Destroy__FP9Spotlight(state->light);
        }
    } else if (params->hasLight) {
        MATRIX4 hand;
        MATRIX43 matrix;
        VEC3 target;
        const VEC4 *forward;
        const VEC4 *view;
        unsigned int material;
        unsigned int i;
        int dimmest;
        const int *range = &D_L02_00247B28;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &hand, 14, 1, 0);
        TransformPoint(&matrix.pos, &hand, &D_L02_002498E0);
        PointAhead(&target, &matrix.pos, &self->matrix.forward, 6.0f);
        Subtract(&matrix.forward, &target, &matrix.pos);
        Normalize(&matrix.forward);
        LookAt(&matrix);
        if (state->light == 0) {
            state->light = Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(&matrix, &D_L02_00212098);
        } else {
            Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(state->light, &matrix);
        }
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L02_002C1B20, 0, 0, 1, 1, 0, 3, 10, 0);
        if (GetCameraMatrix() == 0) {
            return;
        }
        view = &GetCameraMatrix()->forward;
        forward = &self->matrix.forward;

        dimmest = 0;
        for (i = 0; i < 2; i++) {
            MATRIX43 *light = Spotlight_GetMatrix__FP9Spotlight(state->light);
            float facing = __builtin_fabsf(Dot(view, &light->forward));
            float side = __builtin_fabsf(CrossY(forward, view));
            float rightmost = 3.14159274f;
            float leftmost = -3.14159274f;
            unsigned int color = (Brighten(dimmest, *range, facing) << 24) | 0x9999FF;
            float angle = Lerp(&leftmost, &rightmost, side);
            float size;
            float length;
            float radius;

            size = RandomRange(&D_L02_002498F0);
            DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&light->pos, material, size, size, color, angle, 200);
            size = RandomRange(&D_L02_002498F0);
            DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&light->pos, material, size, size, color, angle, 200);

            length = Spotlight_GetLength__FP9Spotlight(state->light);
            if (!D_L02_003471A4) {
                D_L02_003471A0 = Spotlight_GetParams__FP9Spotlight(state->light)->tangent;
                D_L02_003471A4 = 1;
            }
            radius = length * D_L02_003471A0;
            if (DRAW_DrawCone__FifPC8MATRIX43UiUifb(16, radius, light, 0xFFFFFFFF, material, Min(length, 25.0f), 0)) {
                unsigned int coneColor = color + 0x60000000;

                SetObjColor(GetLast3D(_14DrawObjManager$s_singletonInstance.instance), coneColor);
                SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(16, radius, light, 0x3FFFFFFF, material,
                    Min(length, 25.0f), 0, 0, 1);
            }
        }
    }
}
