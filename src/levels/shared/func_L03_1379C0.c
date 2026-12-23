/* func_L03_1379C0 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the last point of a path lies behind the object, for paths of
 * kind 3 only.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Rider {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0xBC];
    VEC3 direction;                         /* 0xF8 */
} Rider;

typedef struct Path {
    int unk_00;                             /* 0x00 */
    VEC4 *points;                           /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount;              /* 0x14 */
} Path;

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int IsKind(int kind, int wanted)
{
    return kind == wanted;
}

static __inline__ int IsBehind(const Rider *self, const VEC3 *point)
{
    VEC3 delta;

    Subtract(&delta, point, &self->pos);
    return Dot(&delta, &self->direction) < 0.0f;
}

int func_L03_1379C0(Rider *self, Path *path, int kind)
{
    return IsKind(kind, 3) && IsBehind(self, (VEC3 *)&path->points[path->pointCount - 1]);
}
