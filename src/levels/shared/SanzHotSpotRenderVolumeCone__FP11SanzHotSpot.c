/* SanzHotSpotRenderVolumeCone__FP11SanzHotSpot -- 1148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a cone-shaped hot spot as a shadow volume: a fan of triangles from the tip to the circle at the far end,
 * placed with the matrix of the hot spot. The fourth component of the points and of the rows of the matrix is
 * copied without being set, and the length of the shadow is left unset.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct AVec3 {
    float x, y, z, w;
} AVec3 __attribute__((aligned(16)));

typedef union AVecF {
    u128 q;
    AVec3 f;
} AVecF;

typedef struct AMtx {
    AVecF row[4];
} AMtx;

typedef struct SanzHotSpot {
    int shape;                      /* 0x00: 0 cone, 1 cylinder */
    int segments;                   /* 0x04 */
    float radius;                   /* 0x08 */
    MATRIX43 matrix;                /* 0x0C */
    unsigned int color;             /* 0x3C */
    unsigned int unk_40;            /* 0x40 */
    float height;                   /* 0x44 */
    unsigned char centered;         /* 0x48 */
    unsigned char cameraInside;     /* 0x49 */
    int blendMode;                  /* 0x4C */
} SanzHotSpot;

/* A list of triangles with no mesh behind it. */
typedef struct AglShadowVolumeMesh {
    void *mesh;                     /* 0x00 */
    unsigned short numTriangles;    /* 0x04 */
    unsigned char skinned;          /* 0x06 */
    void *extra;                    /* 0x08 */
} AglShadowVolumeMesh;

typedef struct AglShadowRenderingElem {
    AMtx localToWorld;              /* 0x00 */
    AVecF direction;                /* 0x40 */
    float length;                   /* 0x50 */
    void *caster;                   /* 0x54 */
    int unk_58;                     /* 0x58 */
    unsigned char unk_5C;           /* 0x5C */
    unsigned char unk_5D;           /* 0x5D */
} AglShadowRenderingElem;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)();                 /* 0x04 */
} VMethod;

typedef struct AglStencilShadows {
    char pad_00[0x48];
    const VMethod *vtable;          /* 0x48 */
} AglStencilShadows;

extern const AVecF _10AVec3Const$NEG_UNIT_Y;
extern AglStencilShadows _23AglStencilShadowMgrBase$s_mainStencilShadowObj;
extern AglShadowVolumeMesh *__19AglShadowVolumeMesh(AglShadowVolumeMesh *self);
extern void _$_19AglShadowVolumeMesh(AglShadowVolumeMesh *self, int flags);

static __inline__ void SetRow(AVec3 *row, const VEC3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    row->x = x;
    row->y = y;
    row->z = z;
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i].f;
}

static __inline__ void MatrixFrom43(AMtx *out, const MATRIX43 *m)
{
    SetRow(Row(out, 0), &m->row[0]);
    SetRow(Row(out, 1), &m->row[1]);
    SetRow(Row(out, 2), &m->row[2]);
    SetRow(Row(out, 3), &m->row[3]);
}

/* Brings an angle back between minus pi and pi. */
static __inline__ float WrapAngle(float a)
{
    float half = a >= 0.0f ? 3.1415927f : -3.1415927f;
    float turns;

    a += half;
    turns = a / 6.2831855f;
    turns = (float)(int)turns;
    a -= turns * 6.2831855f;
    return a - half;
}

/* Parabolic sine approximation for angles in [-pi, pi]. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float magnitude = EeAbs(a);
    float y = a * linear + a * square * magnitude;
    float smooth = 0.225f;

    return y + smooth * (y * EeAbs(y) - y);
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f) {
        a -= 6.28318531f;
    }
    return FastSin(a);
}

static __inline__ void CopyVert(VEC3 *vert, const AVec3 *v)
{
    vert->x = v->x;
    vert->y = v->y;
    vert->z = v->z;
}

/* Renders the triangles as a shadow volume. */
static __inline__ void RenderVolume(AglShadowVolumeMesh *mesh, const AglShadowRenderingElem *elem, const VEC3 *verts)
{
    AglStencilShadows *shadows = &_23AglStencilShadowMgrBase$s_mainStencilShadowObj;
    const VMethod *method = &shadows->vtable[7];

    method->func((char *)shadows + method->delta, mesh, elem, verts);
}

static __inline__ void SetPoint(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void SanzHotSpotRenderVolumeCone__FP11SanzHotSpot(SanzHotSpot *spot)
{
    VEC3 volume[64 * 3];
    AMtx m;
    AVecF tip;
    AVecF from;
    AVecF to;
    const MATRIX43 *matrix = &spot->matrix;
    float radius = spot->radius;
    int segments = spot->segments;
    float height = spot->height;
    int centered = spot->centered;
    float step;
    VEC3 *vert = volume;
    float half;
    float top;
    float bottom;
    float angle;
    float next;
    unsigned int i;

    MatrixFrom43(&m, matrix);
    step = 6.2831855f / (float)segments;
    angle = 0.0f;
    half = height * 0.5f;
    top = height;
    if (centered) {
        top = half;
    }
    bottom = 0.0f;
    if (centered) {
        bottom = -half;
    }
    tip.f.x = 0.0f;
    tip.f.y = 0.0f;
    tip.f.z = bottom;
    next = WrapAngle(angle);
    SetPoint(&from.f, radius * FastCos(next), radius * FastSin(next), top);
    next = WrapAngle(angle + step);
    SetPoint(&to.f, radius * FastCos(next), radius * FastSin(next), top);
    for (i = 0; i < segments; i++) {
        angle += step;
        CopyVert(vert, &tip.f);
        vert++;
        CopyVert(vert, &from.f);
        vert++;
        CopyVert(vert, &to.f);
        vert++;
        from.q = to.q;
        next = WrapAngle(angle + step);
        to.f.x = radius * FastCos(next);
        to.f.y = radius * FastSin(next);
        to.f.z = top;
    }
    {
        AglShadowVolumeMesh mesh;
        AglShadowRenderingElem elem;
        const AglShadowRenderingElem *params;

        __19AglShadowVolumeMesh(&mesh);
        params = &elem;
        mesh.mesh = 0;
        mesh.numTriangles = segments;
        mesh.skinned = 0;
        mesh.extra = 0;
        elem.localToWorld.row[0].q = m.row[0].q;
        elem.localToWorld.row[1].q = m.row[1].q;
        elem.localToWorld.row[2].q = m.row[2].q;
        elem.localToWorld.row[3].q = m.row[3].q;
        elem.direction.q = _10AVec3Const$NEG_UNIT_Y.q;
        elem.caster = 0;
        elem.unk_58 = 0;
        elem.unk_5C = 0;
        elem.unk_5D = 0;
        RenderVolume(&mesh, params, volume);
        _$_19AglShadowVolumeMesh(&mesh, 2);
    }
}
