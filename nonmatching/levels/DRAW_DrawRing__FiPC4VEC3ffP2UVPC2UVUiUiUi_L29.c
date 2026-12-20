/* DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi -- 868 bytes. LEVEL29.REL 0x050AF0 (1 placement).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: dead store, an extra memory access that only steers code
 * generation:: UV_Set(&v[1].uv, t, 1.0f) is stored unconditionally, then
 * both arms of the if/else store v[1].uv again. zero-initialise
 * params.vertCount, pos and radius, then immediately assign them.. Without
 * it: Profile divpad. The last attempt is a different but natural form:
 * each vertex gets a default UV, then a conditional override with no else.
 * It is 0/1 placements exact, and the first difference is at 0x0004, where
 * the 2*pi constant is loaded early and the register allocation differs for
 * the whole function.
 *
 * Builds a flat ring (a triangle strip of inner and outer vertices) as a 3D
 * draw object around a centre, with optional texture coordinate scale and
 * offset, and returns the draw object (null when none could be allocated).
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi_FE.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct UV { float u, v; } UV;
typedef struct ApeRGBA { unsigned char r, g, b, a; } ApeRGBA;

typedef struct MATRIX43 {
    float m[3][3];
    VEC3 pos;
} MATRIX43;

typedef struct RingVert {
    VEC3 pos;                  /* 0x00 */
    char pad_0C[4];
    UV uv;                     /* 0x10 */
    ApeRGBA color;             /* 0x18 */
    char pad_1C[4];
} RingVert;

typedef struct DrawObj {
    RingVert *verts;           /* 0x00 */
    char pad_04[0x14];
    void *mtx;                 /* 0x18 */
} DrawObj;

typedef struct DrawObj3DCreateParams {
    int vertCount;
    const VEC3 *pos;
    float radius;
} DrawObj3DCreateParams;

typedef struct DrawObjManager {
    char pad_0000[0x93B0];
    char mtxPool[1];           /* 0x93B0 */
} DrawObjManager;

extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern int DRAW_GetRingVertexCount__Fi(int n);
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *self, int *idx, const DrawObj3DCreateParams *params);
extern int AllocateMtx__14DrawObjManagerRC8MATRIX43(DrawObjManager *self, const MATRIX43 *m);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *self, unsigned int mat, int cull);
extern void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb);
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);

static __inline__ void AVec3_Set(VEC3 *self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

static __inline__ void UV_Set(UV *self, float u, float v)
{
    self->u = u;
    self->v = v;
}

static __inline__ void SetColor(ApeRGBA *self, unsigned int argb)
{
    ApeRGBA rgba;

    SetARGB__7ApeRGBAUi(&rgba, argb);
    *self = rgba;
}

DrawObj *DRAW_DrawRing__FiPC4VEC3ffP2UVPC2UVUiUiUi(int n, const VEC3 *pos, float innerRadius, float radius,
    UV *offset, const UV *scale, unsigned int innerColor, unsigned int outerColor, unsigned int material)
{
    MATRIX43 m;
    DrawObj3DCreateParams params;
    int idx;
    DrawObj *obj;
    DrawObjManager *mgr;
    RingVert *v;
    float step = (1.0f / (float)n) * 6.2831855f;
    float ratio = innerRadius / radius;
    float angle;
    int i;

    m.m[2][2] = 0.0f;
    m.m[0][0] = radius;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 1.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = 0.0f;
    m.m[1][2] = radius;
    m.pos.x = pos->x;
    m.pos.y = pos->y;
    m.pos.z = pos->z;
    angle = 0.0f;

    params.vertCount = 0;
    params.pos = 0;
    params.radius = 0.0f;
    params.vertCount = DRAW_GetRingVertexCount__Fi(n);
    params.pos = pos;
    params.radius = radius;
    obj = Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(_14DrawObjManager$s_singletonInstance, &idx, &params);
    if (obj == 0) {
        return 0;
    }
    mgr = _14DrawObjManager$s_singletonInstance;
    obj->mtx = mgr->mtxPool + AllocateMtx__14DrawObjManagerRC8MATRIX43(mgr, &m) * 64;
    SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 1);
    v = obj->verts;
    for (i = 0; i <= n; i++) {
        float c = cosf(angle);
        float s = sqrtf(1.0f - c * c);
        float t, x, y, next;

        if (angle < 0.0f) {
            s = -s;
        }
        t = (float)i / (float)n;
        x = ratio * c;
        y = ratio * s;
        SetColor(&v[0].color, innerColor);
        AVec3_Set(&v[0].pos, x, y, 0.0f);
        if (scale != 0 && offset != 0) {
            UV_Set(&v[0].uv, t * scale->u + offset->u, 0.0f);
        } else {
            UV_Set(&v[0].uv, t, 0.0f);
        }
        x = c;
        y = s;
        SetColor(&v[1].color, outerColor);
        AVec3_Set(&v[1].pos, x, y, 0.0f);
        UV_Set(&v[1].uv, t, 1.0f);
        if (scale != 0 && offset != 0) {
            UV_Set(&v[1].uv, t * scale->u + offset->u, 1.0f);
        } else {
            UV_Set(&v[1].uv, t, 1.0f);
        }
        v += 2;
        next = angle + step;
        angle = next - floorf(next * 0.15915494f + 0.5f) * 6.2831855f;
    }
    return obj;
}
