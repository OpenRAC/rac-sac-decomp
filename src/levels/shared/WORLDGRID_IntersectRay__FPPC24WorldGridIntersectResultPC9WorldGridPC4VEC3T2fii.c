/* WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii -- 2016 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the rows and cells a ray crosses and collects every object whose
 * flags match under the mask and whose packed bounds the ray passes through;
 * returns how many were written.
 *
 * Adapted from rac-sac-decomp src/levels/shared/WORLDGRID_IntersectBoxAny__FPC9WorldGridPC4VEC3T1ii.c.
 */

extern float floorf(float x);
extern float ceilf(float x);

typedef struct {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} __attribute__((aligned(16))) VEC4;

typedef struct {
    unsigned short cell; /* 0x0 : index of the bounded entry */
    unsigned char kind;  /* 0x2 */
    unsigned char grid;  /* 0x3 */
    const void *owner;   /* 0x4 */
} WorldGridIntersectResult;

/* Packed bounds: x in bits 0-9, z in bits 10-19, y in bits 20-31. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    unsigned int lo;                          /* 0x04 */
    unsigned int hi;                          /* 0x08 */
    WorldGridIntersectResult result;          /* 0x0C : its first field holds the flags */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    unsigned int lo;                  /* 0x0 */
    unsigned int hi;                  /* 0x4 */
    unsigned short flags;             /* 0x8 */
    unsigned short cell;              /* 0xA */
    WorldGridIntersectResult *result; /* 0xC */
} WorldGridBoundedEntry;

typedef struct {
    WorldGridTransientLink *links; /* 0x0 */
    unsigned short start;          /* 0x4 */
    unsigned short count;          /* 0x6 */
} WorldGridCell;

typedef struct {
    int cols;                       /* 0x00 */
    int rows;                       /* 0x04 */
    VEC3 origin;                    /* 0x08 */
    char pad_14[0x30 - 0x14];
    float cellSizeZ;                /* 0x30 */
    char pad_34[0x44 - 0x34];
    VEC3 fineScale;                 /* 0x44 */
    VEC3 fineSize;                  /* 0x50 */
    char pad_5C[0x60 - 0x5C];
    WorldGridCell *cells;           /* 0x60 */
    WorldGridBoundedEntry *entries; /* 0x64 */
} WorldGrid;

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float MaxFloat(float a, float b)
{
    return (a + b + __builtin_fabsf(a - b)) * 0.5f;
}

/* Which side of the threshold the value lies on: -1 below it, 1 otherwise. */
static __inline__ float Side(float threshold, float v)
{
    return v < threshold ? -1.0f : 1.0f;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ int NotNegative(int v)
{
    return v > -1 ? v : 0;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    *(u128 *)out = *(const u128 *)in;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    VEC4 point;

    point.x = v->x;
    point.y = v->y;
    point.z = v->z;
    CopyVec4(out, &point);
}

static __inline__ float At(const VEC4 *v, int i)
{
    return (&v->x)[i];
}

int WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *pos, const VEC3 *dir, float length, int mask, int value)
{
    VEC3 start;
    VEC3 end;
    VEC3 ray;
    float slope;
    int cols;
    int rows;
    int step;
    int firstZ;
    int z;
    int endZ;
    int nextZ;
    const WorldGridBoundedEntry *entries;
    const WorldGridIntersectResult **out;

    if (dir->x < 0.0f) {
        start.x = pos->x + dir->x * length;
        start.y = pos->y + dir->y * length;
        start.z = pos->z + dir->z * length;
        end.x = pos->x;
        end.y = pos->y;
        end.z = pos->z;
        ray.x = -dir->x;
        ray.y = -dir->y;
        ray.z = -dir->z;
    } else {
        start.x = pos->x;
        start.y = pos->y;
        start.z = pos->z;
        end.x = pos->x + dir->x * length;
        end.y = pos->y + dir->y * length;
        end.z = pos->z + dir->z * length;
        ray.x = dir->x;
        ray.y = dir->y;
        ray.z = dir->z;
    }
    Subtract(&start, &start, &grid->origin);
    Subtract(&end, &end, &grid->origin);
    slope = MaxFloat(0.000001f, ray.z * Side(0.0f, ray.z));
    cols = grid->cols;
    rows = grid->rows;
    if (ray.z < 0.0f) {
        step = -1;
        firstZ = ((int)floorf(grid->fineScale.z * start.z) + 256) >> 9;
        endZ = ((int)ceilf(grid->fineScale.z * end.z) - 256) >> 9;
        if ((firstZ < 0) | (endZ > rows - 1))
            return 0;
        endZ = endZ > -1 ? endZ : 0;
        firstZ = firstZ > rows - 1 ? rows - 1 : firstZ;
    } else {
        step = 1;
        firstZ = ((int)floorf(grid->fineScale.z * start.z) - 256) >> 9;
        endZ = ((int)ceilf(grid->fineScale.z * end.z) + 256) >> 9;
        if ((endZ < 0) | (firstZ > rows - 1))
            return 0;
        endZ = endZ > rows - 1 ? rows - 1 : endZ;
        firstZ = firstZ > -1 ? firstZ : 0;
    }
    endZ += step;
    entries = grid->entries;
    out = results;
    for (z = firstZ; z != endZ; z = nextZ) {
        float startX;
        float endX;
        int x0;
        int x1;

        if (slope < 0.0001f) {
            startX = start.x;
            endX = end.x;
        } else {
            float nearZ = z * grid->cellSizeZ;
            float farZ = nearZ + grid->cellSizeZ;
            float t0;
            float t1;

            {
                float t = (nearZ - start.z) / ray.z, zero = 0.0f;

                t0 = *Clamp(&t, &zero, &length);
            }
            {
                float t = (farZ - start.z) / ray.z, zero = 0.0f;

                t1 = *Clamp(&t, &zero, &length);
            }
            if (t0 <= t1) {
                startX = ray.x * t0 + start.x;
                endX = ray.x * t1 + start.x;
            } else {
                endX = ray.x * t0 + start.x;
                startX = ray.x * t1 + start.x;
            }
        }
        x0 = ((int)floorf(grid->fineScale.x * startX) - 256) >> 9;
        x1 = ((int)ceilf(grid->fineScale.x * endX) + 256) >> 9;
        if (x0 >= cols)
            break;
        nextZ = z + step;
        if (x1 >= 0) {
            int x;
            int offsetZ;

            x1 = x1 > cols - 1 ? cols - 1 : x1;
            offsetZ = z * 512 - 256;
            for (x = NotNegative(x0); x <= x1; x++) {
                const WorldGridCell *cell = &(grid->cells + z * cols)[x];
                int offsetX = x * 512 - 256;
                const WorldGridTransientLink *link = cell->links;
                const WorldGridBoundedEntry *entry = &entries[cell->start];
                const WorldGridBoundedEntry *last = entry + cell->count;

                while (1) {
                    unsigned int lo;
                    unsigned int hi;
                    int flags;

                    if (link != 0) {
                        flags = link->result.cell;
                        lo = link->lo;
                        hi = link->hi;
                        *out = &link->result;
                        link = link->next;
                    } else if (entry != last) {
                        flags = entry->flags;
                        lo = entry->lo;
                        hi = entry->hi;
                        *out = entry->result;
                        entry++;
                    } else {
                        break;
                    }
                    if ((flags & mask) == value) {
                        int minX = (lo & 0x3FF) + offsetX;
                        int minY = lo >> 20;
                        int minZ = ((lo >> 10) & 0x3FF) + offsetZ;
                        int maxX = (hi & 0x3FF) + offsetX;
                        int maxY = hi >> 20;
                        int maxZ = ((hi >> 10) & 0x3FF) + offsetZ;
                        VEC4 from; /* the segment, then the box, one after the other */

                        SetPoint(&from, &start);
                        {
                            VEC4 to;

                            SetPoint(&to, &end);
                            {
                                VEC4 min;
                                VEC4 max;
                                float enter = 0.0f;
                                float leave = 1.0f;
                                unsigned int i;

                                min.x = minX * grid->fineSize.x;
                                min.y = minY * grid->fineSize.y;
                                min.z = minZ * grid->fineSize.z;
                                max.x = maxX * grid->fineSize.x;
                                max.y = maxY * grid->fineSize.y;
                                max.z = maxZ * grid->fineSize.z;
                                for (i = 0; i < 3; i++) {
                                    float lower = At(&min, i);
                                    float upper = At(&max, i);
                                    float a = At(&from, i);
                                    float b = At(&to, i);
                                    float t0;
                                    float t1;

                                    if (a < b) {
                                        float delta;

                                        if (upper < a || b < lower)
                                            break;
                                        delta = b - a;
                                        t0 = a < lower ? (lower - a) / delta : 0.0f;
                                        t1 = upper < b ? (upper - a) / delta : 1.0f;
                                    } else {
                                        float delta;

                                        if (upper < b || a < lower)
                                            break;
                                        delta = b - a;
                                        t0 = upper < a ? (upper - a) / delta : 0.0f;
                                        t1 = b < lower ? (lower - a) / delta : 1.0f;
                                    }
                                    if (enter < t0)
                                        enter = t0;
                                    if (t1 < leave)
                                        leave = t1;
                                    if (leave < enter)
                                        break;
                                }
                                if (i >= 3)
                                    out++;
                            }
                        }
                    }
                }
            }
        }
    }
    return out - results;
}
