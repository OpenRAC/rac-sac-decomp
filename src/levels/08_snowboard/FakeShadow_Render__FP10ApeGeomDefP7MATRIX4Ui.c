/* FakeShadow_Render__FP10ApeGeomDefP7MATRIX4Ui -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the fake shadow of an object as a cone pointing down from above it.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4 __attribute__((aligned(16)));
typedef struct { VEC3 row[4]; } MATRIX43;
struct ApeGeomDef;

extern void CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(const VEC4 *face, MATRIX4 *matrix);
extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int kind, float radius,
    const MATRIX43 *matrix, unsigned int color, unsigned int texture, float height, int a, int b, int blend);

static __inline__ void Set(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyXYZ(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ VEC3 *Row43(MATRIX43 *m, int i)
{
    return &m->row[i];
}

static __inline__ VEC4 *Row(MATRIX4 *m, int i)
{
    return &m->row[i];
}

static __inline__ void ToMatrix43(MATRIX43 *out, MATRIX4 *in)
{
    CopyXYZ(Row43(out, 0), Row(in, 0));
    CopyXYZ(Row43(out, 1), Row(in, 1));
    CopyXYZ(Row43(out, 2), Row(in, 2));
    CopyXYZ(Row43(out, 3), Row(in, 3));
}

void FakeShadow_Render__FP10ApeGeomDefP7MATRIX4Ui(struct ApeGeomDef *geom, MATRIX4 *matrix, unsigned int color)
{
    MATRIX43 cone;
    MATRIX4 facing;
    VEC4 down;

    Set(&down, 0.0f, -1.0f, 0.0f);
    CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(&down, &facing);
    Set(Row(&facing, 3), matrix->row[3].x, matrix->row[3].y + 5.0f, matrix->row[3].z);
    ToMatrix43(&cone, &facing);
    SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(0x10, 2.5f, &cone, color, 0, 6.0f, 0, 0, 0);
}
