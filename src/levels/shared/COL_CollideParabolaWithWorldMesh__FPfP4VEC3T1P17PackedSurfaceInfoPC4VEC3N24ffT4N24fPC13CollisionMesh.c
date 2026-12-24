/* COL_CollideParabolaWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4N24fPC13CollisionMesh -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first triangle of a cell grid that a sphere hits while it moves
 * with a start velocity and an acceleration. Time is rescaled by the square
 * root of the acceleration length, all triangles of the cells in the bounds
 * are tested with a shrinking time limit, and on a hit the time, the triangle
 * normal and its surface word are written and 1 is returned; otherwise 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_118478.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short words[2];
} Surface;

typedef struct {
    unsigned short index[3];
    char pad_06[2];
    Vec3 normal;
    char pad_14[0x48 - 0x14];
    Surface surface;
} Face;

typedef struct {
    char pad_00[8];
    Vec3 *vertices;
    Face *faces;
    unsigned short *counts;
    unsigned short **lists;
} Grid;

extern float sqrtf(float x);
extern int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *a, int *b, int *c, int *d, int *e, int *f, int *g, int *h, Grid *grid, Vec3 *lo, Vec3 *hi);
extern int func_L01_1932D0(float *time, Vec3 *contact, Vec3 *pos, Vec3 *vel, Vec3 *acc, Vec3 *clip, Face *face,
                       Vec3 *vertices, float radius, float max_time, float offset);

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *d, float s, Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int COL_CollideParabolaWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4N24fPC13CollisionMesh(float *time, Vec3 *contact, Vec3 *normal, Surface *surface, Vec3 *pos, Vec3 *vel, Vec3 *acc, Vec3 *lo,
                Vec3 *hi, Vec3 *clip, Grid *grid, float radius, float max_time, float offset)
{
    Vec3 v;
    Vec3 a;
    int z0, z1, zs, y0, y1, ys, x0, x1;
    float found;
    float scale;
    float inv;
    Face *hit;
    Face *faces;
    Vec3 *vertices;
    Face *face;
    unsigned short *counts;
    unsigned short **lists;
    unsigned short *list;
    int x, y, z;
    int i, count;

    if (!COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&z0, &z1, &zs, &y0, &y1, &ys, &x0, &x1, grid, lo, hi)) {
        return 0;
    }
    scale = sqrtf(Length(acc));
    max_time *= scale;
    inv = 1.0f / scale;
    Scale(&v, inv, vel);
    Scale(&a, inv * inv, acc);
    hit = 0;
    faces = grid->faces;
    vertices = grid->vertices;
    for (z = z0; z != z1; z += zs) {
        for (y = y0; y != y1; y += ys) {
            counts = grid->counts + (z + y);
            lists = grid->lists + (z + y);
            for (x = x0; x != x1; x++) {
                count = counts[x];
                list = lists[x];
                for (i = 0; i < count; i++) {
                    face = &faces[list[i]];
                    if (func_L01_1932D0(&found, contact, pos, &v, &a, clip, face, vertices, radius, max_time, offset)) {
                        max_time = found;
                        hit = face;
                    }
                }
            }
        }
    }
    if (hit != 0) {
        *time = max_time * inv;
        Copy(normal, &hit->normal);
        *surface = hit->surface;
        return 1;
    }
    return 0;
}
