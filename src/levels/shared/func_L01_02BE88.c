/* func_L01_02BE88 -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shortens the travel of a snowman against the triangles of a moby's collision mesh,
 * leaving out those with a masked flag: the ray is brought into the space of the
 * scaled mesh matrix, tested against its bounding box and then against each
 * triangle. The retail code itself computes and stores the end point and the travel
 * vector for each triangle tested; neither is ever read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;     /* 0x00 */
    VEC4 forward;   /* 0x10 */
    VEC4 up;        /* 0x20 */
    VEC4 pos;       /* 0x30 */
} MATRIX4;

typedef struct ColFileTriangle {
    char pad_00[0x48];
    unsigned short flags;   /* 0x48 */
    char pad_4A[2];
} ColFileTriangle;

typedef struct ColFileMesh {
    int unk_00;
    int triangleCount;           /* 0x04 */
    VEC3 *vertices;              /* 0x08 */
    ColFileTriangle *triangles;  /* 0x0C */
    char pad_10[0x28];
    VEC3 boxMin;                 /* 0x38 */
    VEC3 boxMax;                 /* 0x44 */
} ColFileMesh;

extern float sqrtf(float x);
extern int func_L01_02B8C0(const VEC3 *boxMin, const VEC3 *boxMax, const MATRIX4 *m, const VEC3 *pos, const VEC3 *dir, float invScaleSq, float length, float radius, float endRadius);
extern float MOBYCOLL_CompressSnowmanByTriangle__FPC4VEC3T0fffPC15ColFileTriangleT0(const VEC3 *pos, const VEC3 *dir, float length, float radius, float growth, const ColFileTriangle *triangle, const VEC3 *vertices);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Dot(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void ToLocal(VEC3 *out, const MATRIX4 *m, const VEC3 *v, float scale)
{
    out->x = Dot(v, &m->right) * scale;
    out->y = Dot(v, &m->forward) * scale;
    out->z = Dot(v, &m->up) * scale;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

float func_L01_02BE88(const VEC3 *pos, const VEC3 *dir, float length, float radius, float growth, const ColFileMesh *mesh, const MATRIX4 *m, int mask)
{
    VEC3 localDir;
    VEC3 offset;
    VEC3 localPos;
    VEC3 end;
    VEC3 travel;
    const ColFileTriangle *triangle;
    const ColFileTriangle *last;
    const VEC3 *vertices;
    float scale = Length(&m->right);
    float invScale = 1.0f / scale;
    float invScaleSq = invScale * invScale;
    float localRadius = radius * invScale;
    float localLength;

    if (!func_L01_02B8C0(&mesh->boxMin, &mesh->boxMax, m, pos, dir, invScaleSq, length, localRadius, (radius + growth * length) * invScale))
        return length;

    localLength = length * invScale;
    ToLocal(&localDir, m, dir, invScale);
    Sub(&offset, pos, (const VEC3 *)&m->pos);
    ToLocal(&localPos, m, &offset, invScaleSq);
    vertices = mesh->vertices;
    triangle = mesh->triangles;
    last = triangle + mesh->triangleCount;
    for (; triangle != last; triangle++) {
        if (!(triangle->flags & mask)) {
            AddScaled(&end, &localPos, &localDir, localLength);
            Sub(&travel, &end, &localPos);
            localLength = MOBYCOLL_CompressSnowmanByTriangle__FPC4VEC3T0fffPC15ColFileTriangleT0(&localPos, &localDir, localLength, localRadius, growth, triangle, vertices);
            if (localLength < 9.765625e-4f)
                break;
        }
    }
    return localLength * scale;
}
