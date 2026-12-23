/* COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi
 * -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the grid cells crossed by a line from a start point along a direction
 * and tests the triangles of each cell. Triangles with a reject flag set,
 * nearly parallel to the line, beyond the nearest hit or missing one of the
 * three edge planes are skipped. When a triangle was hit it writes the
 * distance, the plane normal and the surface tag and returns 1; otherwise it
 * returns 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1161A0.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 n;
    float d;
} Plane;

typedef struct {
    unsigned short flags;
    unsigned short material;
} Tag;

typedef struct {
    char pad_00[8];
    Plane face;
    Plane edge[3];
    Tag tag;
} Triangle;

typedef struct {
    char pad_00[0xC];
    Triangle *triangles;
    unsigned short *counts;
    unsigned short **lists;
    char pad_18[8];
    int cells_x;
    int cells_y;
} Grid;

typedef struct {
    unsigned int done;
    int cell[3];
    int limit[3];
    int step[3];
    float base;
    float t[3];
    float dt[3];
} Walk;

extern float fabsf(float x);
extern int COL_GetGridRayIterator__FP24CollisionGridRayIteratorPC4VEC3T1fPC13CollisionMesh(Walk *walk, Vec3 *start, Vec3 *dir, Grid *grid, float limit);
extern int COL_StepGridRayIterator__FP24CollisionGridRayIteratorf(Walk *walk, float limit);

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Distance(Plane *p, Vec3 *v)
{
    return p->n.x * v->x + p->n.y * v->y + p->n.z * v->z + p->d;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(float limit, float *out_t, Vec3 *out_normal, Tag *out_tag, Vec3 *start, Vec3 *dir, Grid *grid, unsigned int reject)
{
    Walk walk;
    Vec3 hit;
    Triangle *best;
    Triangle *triangles;
    Triangle *tri;
    unsigned short *it;
    unsigned short *end;
    float nearest;
    float half;
    float speed;
    float t;
    int cell;

    if (!COL_GetGridRayIterator__FP24CollisionGridRayIteratorPC4VEC3T1fPC13CollisionMesh(&walk, start, dir, grid, limit))
        return 0;
    best = 0;
    nearest = limit;
    triangles = grid->triangles;
    half = nearest * 0.5f;
    do {
        cell = walk.cell[0] + walk.cell[1] * grid->cells_x + walk.cell[2] * grid->cells_x * grid->cells_y;
        it = grid->lists[cell];
        end = it + grid->counts[cell];
        for (; it != end; it++) {
            tri = &triangles[*it];
            if (tri->tag.flags & reject)
                continue;
            speed = Dot(&tri->face.n, dir);
            if (fabsf(speed) < 0.0009765625f)
                continue;
            t = -Distance(&tri->face, start) / speed;
            if (fabsf(t - half) > half)
                continue;
            hit.x = start->x + dir->x * t;
            hit.y = start->y + dir->y * t;
            hit.z = start->z + dir->z * t;
            if (Distance(&tri->edge[0], &hit) > 0.0f)
                continue;
            if (Distance(&tri->edge[1], &hit) > 0.0f)
                continue;
            if (Distance(&tri->edge[2], &hit) > 0.0f)
                continue;
            nearest = t;
            best = tri;
            half = nearest * 0.5f;
        }
    } while (COL_StepGridRayIterator__FP24CollisionGridRayIteratorf(&walk, nearest));
    if (best) {
        *out_t = nearest;
        Copy(out_normal, &best->face.n);
        *out_tag = best->tag;
        return 1;
    }
    return 0;
}
