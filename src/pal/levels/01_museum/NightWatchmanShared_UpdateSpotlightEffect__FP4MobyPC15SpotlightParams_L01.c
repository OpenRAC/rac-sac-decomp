/* NightWatchmanShared_UpdateSpotlightEffect__FP4MobyPC15SpotlightParams -- 1284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the spotlight of a night watchman along its view: creates the light the first time, then moves
 * it and draws its cone, as wide as the light's angle makes it. The nearer the camera comes to the
 * axis of the cone, the fainter the cone; from inside the light only its hot spot is entered.
 * As in the retail code, the near limit of the fade is worked out again after the clamp, the last object
 * is looked up again for each use, and both clamps test their upper bound twice.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Spotlight Spotlight;

typedef struct SpotlightParams {
    int unk_00;                     /* 0x00 */
    float range;                    /* 0x04 */
    int unk_08;                     /* 0x08 */
    unsigned int color;             /* 0x0C */
} SpotlightParams;

/* Three axes and a position, without padding. */
typedef struct PlainMatrix {
    VEC3 left;                      /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
} PlainMatrix;

typedef struct NightWatchmanState {
    char pad_00[8];
    VEC3 lightPos;                  /* 0x08 */
    VEC3 lightDir;                  /* 0x14 */
    char pad_20[0xC];
    Spotlight *light;               /* 0x2C */
    char pad_30[0x48];
    unsigned char lightOn;          /* 0x78 */
} NightWatchmanState;

typedef struct Moby {
    char pad_00[0x58];
    NightWatchmanState *state;      /* 0x58 */
} Moby;

typedef struct Color {
    unsigned char r, g, b, a;
} Color;

typedef struct DrawObj {
    char pad_00[8];
    Color color;                    /* 0x08 */
    int texture;                    /* 0x0C */
    char pad_10[0x10];
    unsigned int flags;             /* 0x20 */
} DrawObj;

typedef struct DrawObjManager {
    char pad_0000[8];
    DrawObj objects[1];             /* 0x0008 */
    char pad_002C[0xC9F0];
    short objectCount;              /* 0xCA1C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;       /* 0x00 */
} DrawObjManagerRef;

typedef struct Camera {
    char pad_000[0x170];
    AVec3 position;                 /* 0x170 */
} Camera;

extern char *g_pMcpGlobals;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern float D_L01_0026D0C0;
extern float D_L01_0026D0C4;
extern int D_L01_0026D0BC;
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern Spotlight *Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const PlainMatrix *matrix, const SpotlightParams *params);
extern void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(Spotlight *light, const PlainMatrix *matrix);
extern float Spotlight_GetLength__FP9Spotlight(Spotlight *light);
extern const SpotlightParams *Spotlight_GetParams__FP9Spotlight(Spotlight *light);
extern float GetDistSqFromLineToPos__14DrawObjManagerRC5AVec3N21Rf(const AVec3 *start, const AVec3 *dir, const AVec3 *pos, float *along);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern DrawObj *DRAW_DrawCone__FifPC8MATRIX43UiUifb(int sides, float radius, const PlainMatrix *matrix, unsigned int color, unsigned int material, float length, int capped);
extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int sides, float radius, const PlainMatrix *matrix, unsigned int color, unsigned int material, float length, int capped, int flag, int blend);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CompleteAxes(PlainMatrix *out)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->left, &out->up, &out->forward);
}

static __inline__ void FromVec3(AVec3 *out, const VEC3 *v)
{
    AVec3_Set(out, v->x, v->y, v->z);
}

static __inline__ Camera *GetCamera(void)
{
    return *(Camera **)(g_pMcpGlobals + 0x18000 + 0x4094);
}

static __inline__ float Wave(float x)
{
    float k = 0.225f;

    x += k * (x * EeAbs(x) - x);
    return x;
}

/* The sine as a parabola; the angle is a constant, the products with it are folded. */
static __inline__ float FastSin(float a)
{
    return Wave(EeAbs(a) * (-0.4052847f * a) + 1.27323954f * a);
}

static __inline__ float FastTan(float a)
{
    float zero = 0.0f;
    float c = FastSin(a + 1.5707964f);

    if (c == zero)
        return zero;
    return FastSin(a) / c;
}

static __inline__ float ConeRadius(float length, float angle)
{
    return FastTan(angle) * length;
}

static __inline__ float Square(float x)
{
    return x * x;
}

/* The object made last. */
static __inline__ DrawObj *GetLastObject(void)
{
    DrawObjManager *manager = _14DrawObjManager$s_singletonInstance.instance;

    return manager->objectCount > 0 ? &manager->objects[manager->objectCount - 1] : &manager->objects[0];
}

static __inline__ void SetColor(DrawObj *self, const Color *color)
{
    self->flags |= 1;
    self->color = *color;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

static __inline__ float Clamp(float x, float low, float high)
{
    return MAX(low, MIN(x, high));
}

void NightWatchmanShared_UpdateSpotlightEffect__FP4MobyPC15SpotlightParams(Moby *self, const SpotlightParams *params)
{
    NightWatchmanState *state = self->state;
    PlainMatrix matrix;

    Copy3(&matrix.pos, &state->lightPos);
    Copy3(&matrix.forward, &state->lightDir);
    CompleteAxes(&matrix);
    if (state->light == 0) {
        state->light = Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(&matrix, params);
    } else {
        AVec3 camera;
        AVec3 start;
        AVec3 dir;
        float along;
        float distSq;
        float radiusSq;
        float length;
        float width;
        float fade;
        float range;
        float far;
        float near;
        float clamped;
        unsigned int material;
        unsigned int color;
        int alpha;

        Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(state->light, &matrix);
        camera.q = GetCamera()->position.q;
        FromVec3(&start, &matrix.pos);
        FromVec3(&dir, &matrix.forward);
        Normalize(&dir);
        distSq = GetDistSqFromLineToPos__14DrawObjManagerRC5AVec3N21Rf(&start, &dir, &camera, &along);
        radiusSq = Square(ConeRadius(along, 0.26179934f));
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, 0, 1, 0, 0, 0, 0, 3, 0, 0);
        length = Spotlight_GetLength__FP9Spotlight(state->light);
        width = length * 0.267807305f;
        color = Spotlight_GetParams__FP9Spotlight(state->light)->color;
        alpha = (int)((int)(color >> 24) * 0.15f);
        color &= 0xFFFFFF;
        color |= alpha << 24;
        far = D_L01_0026D0C4;
        near = radiusSq + D_L01_0026D0C0;
        range = far - near;
        clamped = MAX(near, MIN(distSq, far));
        fade = (clamped - (radiusSq + D_L01_0026D0C0)) / range;
        if (distSq > radiusSq + D_L01_0026D0C0) {
            if (DRAW_DrawCone__FifPC8MATRIX43UiUifb(16, width, &matrix, color, material, length, 0)) {
                Color faded;
                float alpha;
                float shown;

                GetLastObject()->texture = D_L01_0026D0BC;
                faded = GetLastObject()->color;
                alpha = faded.a * 0.00392156886f * fade;
                shown = Clamp(alpha, 0.0f, 255.0f);
                faded.a = (int)(shown * 255.0f);
                SetColor(GetLastObject(), &faded);
                SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(16, width, &matrix, color, material, length, 0, 0, 1);
            }
        } else {
            SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(16, width, &matrix, color, material, length, 0, 1, 1);
        }
    }
    state->lightOn = 1;
}
