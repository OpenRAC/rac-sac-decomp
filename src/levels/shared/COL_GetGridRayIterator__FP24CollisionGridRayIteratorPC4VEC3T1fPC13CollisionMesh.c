/* COL_GetGridRayIterator__FP24CollisionGridRayIteratorPC4VEC3T1fPC13CollisionMesh -- 1856 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips a ray to the bounds of a collision mesh and prepares the record that
 * walks the cells of its grid. Returns 0 when the ray misses the bounds.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollisionGridRayIterator {
    int flags;          /* 0x00: one bit per finished axis */
    int cell[3];        /* 0x04 */
    int limit[3];       /* 0x10 */
    int delta[3];       /* 0x1C */
    float base;         /* 0x28 */
    float t[3];         /* 0x2C */
    float dt[3];        /* 0x38 */
} CollisionGridRayIterator;

typedef struct CollisionMesh {
    char pad_00[0x20];
    int cells[3];       /* 0x20 */
    VEC3 cellSize;      /* 0x2C */
    VEC3 mins;          /* 0x38 */
    VEC3 maxs;          /* 0x44 */
} CollisionMesh;

#define RAY_EPSILON 0.00001f

extern const float D_L01_002BA8A8;

extern int ClipRayByAABB__FPfT0PC4VEC3T2fT2T2(float *tmin, float *tmax, const VEC3 *origin, const VEC3 *dir,
                                              float length, const VEC3 *center, const VEC3 *extent);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Along(VEC3 *out, const VEC3 *origin, const VEC3 *dir, float t)
{
    Set(out, origin->x + dir->x * t, origin->y + dir->y * t, origin->z + dir->z * t);
}

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    if (*value >= *low)
        return *high < *value ? high : value;
    return low;
}

#define CLAMP_CELL(out, pos, size, last)         \
    {                                            \
        int index = (int)((pos) / (size));       \
        int first = 0;                           \
        (out) = *Clamp(&index, &first, &(last)); \
    }

int COL_GetGridRayIterator__FP24CollisionGridRayIteratorPC4VEC3T1fPC13CollisionMesh(
    CollisionGridRayIterator *it, const VEC3 *origin, const VEC3 *dir, float length, const CollisionMesh *mesh)
{
    VEC3 center;
    VEC3 extent;
    VEC3 start;
    VEC3 end;
    VEC3 span;
    VEC3 localStart;
    VEC3 localEnd;
    VEC3 corner;
    float tmin;
    float tmax;
    int lastX;
    int lastY;
    int lastZ;

    Middle(&center, &mesh->mins, &mesh->maxs);
    Sub(&extent, &center, &mesh->mins);
    if (!ClipRayByAABB__FPfT0PC4VEC3T2fT2T2(&tmin, &tmax, origin, dir, length, &center, &extent))
        return 0;

    tmin += RAY_EPSILON;
    tmax -= RAY_EPSILON;
    Along(&start, origin, dir, tmin);
    Along(&end, origin, dir, tmax);
    Sub(&span, &end, &start);
    Sub(&localStart, &start, &mesh->mins);
    Sub(&localEnd, &end, &mesh->mins);
    lastX = mesh->cells[0] - 1;
    lastY = mesh->cells[1] - 1;
    lastZ = mesh->cells[2] - 1;
    it->base = tmin;
    CLAMP_CELL(it->cell[0], localStart.x, mesh->cellSize.x, lastX)
    CLAMP_CELL(it->cell[1], localStart.y, mesh->cellSize.y, lastY)
    CLAMP_CELL(it->cell[2], localStart.z, mesh->cellSize.z, lastZ)
    CLAMP_CELL(it->limit[0], localEnd.x, mesh->cellSize.x, lastX)
    CLAMP_CELL(it->limit[1], localEnd.y, mesh->cellSize.y, lastY)
    CLAMP_CELL(it->limit[2], localEnd.z, mesh->cellSize.z, lastZ)
    it->delta[0] = 0;
    it->delta[1] = 0;
    it->delta[2] = 0;
    if (it->cell[0] == it->limit[0] && it->cell[1] == it->limit[1] && it->cell[2] == it->limit[2]) {
        it->flags = 7;
    } else {
        it->flags = 0;
        corner.x = mesh->mins.x + mesh->cellSize.x * (float)it->cell[0];
        corner.y = mesh->mins.y + mesh->cellSize.y * (float)it->cell[1];
        corner.z = mesh->mins.z + mesh->cellSize.z * (float)it->cell[2];

        if (span.x < -RAY_EPSILON) {
            float inverse = 1.0f / span.x;
            it->delta[0] = -1;
            it->t[0] = (corner.x - start.x) * inverse;
            it->dt[0] = -mesh->cellSize.x * inverse;
            if (it->cell[0] <= it->limit[0])
                it->flags |= 1;
        } else if (span.x > RAY_EPSILON) {
            float inverse;

            corner.x += mesh->cellSize.x;
            inverse = 1.0f / span.x;
            it->delta[0] = 1;
            it->t[0] = (corner.x - start.x) * inverse;
            it->dt[0] = mesh->cellSize.x * inverse;
            if (it->cell[0] >= it->limit[0])
                it->flags |= 1;
        } else {
            it->t[0] = D_L01_002BA8A8;
            it->flags |= 1;
        }

        if (span.y < -RAY_EPSILON) {
            float inverse = 1.0f / span.y;
            it->delta[1] = -1;
            it->t[1] = (corner.y - start.y) * inverse;
            it->dt[1] = -mesh->cellSize.y * inverse;
            if (it->cell[1] <= it->limit[1])
                it->flags |= 2;
        } else if (span.y > RAY_EPSILON) {
            float inverse;

            corner.y += mesh->cellSize.y;
            inverse = 1.0f / span.y;
            it->delta[1] = 1;
            it->t[1] = (corner.y - start.y) * inverse;
            it->dt[1] = mesh->cellSize.y * inverse;
            if (it->cell[1] >= it->limit[1])
                it->flags |= 2;
        } else {
            it->t[1] = D_L01_002BA8A8;
            it->flags |= 2;
        }

        if (span.z < -RAY_EPSILON) {
            float inverse = 1.0f / span.z;
            it->delta[2] = -1;
            it->t[2] = (corner.z - start.z) * inverse;
            it->dt[2] = -mesh->cellSize.z * inverse;
            if (it->cell[2] <= it->limit[2])
                it->flags |= 4;
        } else if (span.z > RAY_EPSILON) {
            float inverse;

            corner.z += mesh->cellSize.z;
            inverse = 1.0f / span.z;
            it->delta[2] = 1;
            it->t[2] = (corner.z - start.z) * inverse;
            it->dt[2] = mesh->cellSize.z * inverse;
            if (it->cell[2] >= it->limit[2])
                it->flags |= 4;
        } else {
            it->t[2] = D_L01_002BA8A8;
            it->flags |= 4;
        }
    }
    return 1;
}
