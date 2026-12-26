/* SanzHotSpotRenderVolumeCylinder__FP11SanzHotSpot -- 1728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a cylinder-shaped hot spot as a shadow volume: two triangles for every side and one for the cap at the
 * bottom, placed with the matrix of the hot spot. The fourth component of the rows of the matrix is copied
 * without being set, and the length of the shadow is left unset.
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
extern const AVecF _10AVec3Const$ZERO;
extern AglStencilShadows _23AglStencilShadowMgrBase$s_mainStencilShadowObj;
extern AVec3 *CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);
extern AMtx *Normalize__4AMtx(AMtx *self);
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

/* The part of a number left over by a division by another. */
static __inline__ float Remainder(float a, float b)
{
    float turns = a / b;

    turns = (float)(int)turns;
    return a - turns * b;
}

/* Brings an angle back between minus pi and pi. */
static __inline__ float WrapAngle(float a)
{
    float half = a >= 0.0f ? 3.1415927f : -3.1415927f;

    return Remainder(a + half, 6.2831855f) - half;
}

/* Parabolic sine approximation for angles in [-pi, pi]. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float smooth;
    float magnitude = EeAbs(a);
    float y = linear * a + square * a * magnitude;

    smooth = 0.225f;
    y += smooth * (y * EeAbs(y) - y);
    return y;
}

static __inline__ float FastCos(float a)
{
    float shifted = a + 1.57079633f;

    if (shifted > 3.14159265f) {
        shifted -= 6.28318531f;
    }
    return FastSin(shifted);
}

static __inline__ void SetVert(VEC3 *vert, float x, float y, float z)
{
    vert->x = x;
    vert->y = y;
    vert->z = z;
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

void SanzHotSpotRenderVolumeCylinder__FP11SanzHotSpot(SanzHotSpot *spot)
{
    VEC3 volume[64 * 3];
    VEC3 *verts = volume;
    AMtx m;
    AVec3 scale;
    AVecF center;
    const MATRIX43 *matrix = &spot->matrix;
    float radius = spot->radius;
    int segments = spot->segments;
    float height = spot->height;
    int centered = spot->centered;
    unsigned int vertCount;
    float step;
    float top;
    float bottom;
    float angle;
    int k;
    unsigned int i;
    unsigned int j;

    MatrixFrom43(&m, matrix);
    vertCount = segments * 9;
    CalcScale__C4AMtxR5AVec3(&m, &scale);
    Normalize__4AMtx(&m);
    step = 6.2831855f / (float)segments;
    top = height;
    if (centered) {
        top = height * 0.5f;
        bottom = -height * 0.5f;
    } else {
        bottom = 0.0f;
    }
    angle = 0.0f;
    for (i = 0, k = 0; i < segments; i++, angle += step) {
        float a0;
        float a1;
        float x0;
        float y0;
        float x1;
        float y1;

        a0 = WrapAngle(angle);
        x0 = radius * FastCos(a0) * scale.x;
        y0 = radius * FastSin(a0) * scale.y;
        a1 = WrapAngle(angle + step);
        x1 = radius * FastCos(a1) * scale.x;
        y1 = radius * FastSin(a1) * scale.y;
        SetVert(&verts[k], x0, y0, bottom);
        k++;
        SetVert(&verts[k], x0, y0, top);
        k++;
        SetVert(&verts[k], x1, y1, bottom);
        k++;
        SetVert(&verts[k], x1, y1, bottom);
        k++;
        SetVert(&verts[k], x0, y0, top);
        k++;
        SetVert(&verts[k], x1, y1, top);
        k++;
    }
    angle = 0.0f;
    center.q = _10AVec3Const$ZERO.q;
    center.f.z = bottom;
    for (j = 0; j < segments; j++, angle += step) {
        float a0;
        float a1;
        float x0;
        float y0;
        float x1;
        float y1;

        a0 = WrapAngle(angle);
        x0 = radius * FastCos(a0) * scale.x;
        y0 = radius * FastSin(a0) * scale.y;
        a1 = WrapAngle(angle + step);
        x1 = radius * FastCos(a1) * scale.x;
        y1 = radius * FastSin(a1) * scale.y;
        CopyVert(&verts[k], &center.f);
        k++;
        verts[k].x = x0;
        verts[k].y = y0;
        verts[k].z = center.f.z;
        k++;
        verts[k].x = x1;
        verts[k].y = y1;
        verts[k].z = center.f.z;
        k++;
    }
    {
        AglShadowVolumeMesh mesh;
        AglShadowRenderingElem elem;
        const AglShadowRenderingElem *params;

        __19AglShadowVolumeMesh(&mesh);
        params = &elem;
        mesh.mesh = 0;
        mesh.numTriangles = vertCount / 3;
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
