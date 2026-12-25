/* Level06Box_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4fPC13CollisionMesh20Level06BoxCollFilteri -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the grid cells overlapped by a sphere for the triangle nearest to its
 * center whose contact the box filter accepts, skipping triangles whose flags match
 * the mask, and narrows the radius with every hit. Returns 1 and writes the distance,
 * the nearest point, the triangle's normal and its four-byte tag, or returns 0.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_113E90.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned short flags;
    unsigned short id;
} Tag;

typedef struct {
    char pad_00[8];
    Vec3 normal_08;
    char pad_14[0x34];
    Tag tag_48;
} Face;

typedef struct {
    char pad_00[8];
    Vec3 *verts_08;
    Face *faces_0C;
    unsigned short *counts_10;
    unsigned short **lists_14;
} Grid;

extern int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *a, int *b, int *c, int *d, int *e, int *f, int *g, int *h, Grid *grid, Vec3 *mn, Vec3 *mx);
extern int COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(Vec3 *out, Face *face, Vec3 *verts, Vec3 *center, float r);
extern int Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter(const Vec3 *point, const Vec3 *normal,
    const Vec3 *center, const Vec3 *extents, int filter);
extern float sqrtf(float x);

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Length(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(s);
}

static __inline__ void SetCorner(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int Level06Box_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4fPC13CollisionMesh20Level06BoxCollFilteri(float *dist, Vec3 *out, Vec3 *normal, Tag *tag, Vec3 *center,
    Vec3 *extents, float r, Grid *grid, int filter, int mask)
{
    Vec3 lo;
    Vec3 hi;
    Vec3 hit;
    Vec3 d;
    int i0, i1, istep;
    int j0, j1, jstep;
    int k0, k1;
    int i, j, k;
    int n;
    int q;
    Face *best;
    Face *faces;
    Vec3 *verts;
    unsigned short *counts;
    unsigned short **lists;
    unsigned short *list;
    Face *face;

    SetCorner(&lo, center->x - r, center->y - r, center->z - r);
    hi.x = center->x + r;
    hi.y = center->y + r;
    hi.z = center->z + r;
    if (!COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&i0, &i1, &istep, &j0, &j1, &jstep, &k0, &k1, grid, &lo, &hi)) {
        return 0;
    }
    best = 0;
    faces = grid->faces_0C;
    verts = grid->verts_08;
    for (i = i0; i != i1; i += istep) {
        for (j = j0; j != j1; j += jstep) {
            counts = grid->counts_10 + (i + j);
            lists = grid->lists_14 + (i + j);
            for (k = k0; k != k1; k++) {
                n = counts[k];
                list = lists[k];
                for (q = 0; q < n; q++) {
                    face = &faces[list[q]];
                    if (!(face->tag_48.flags & mask)) {
                        if (COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(&hit, face, verts, center, r)
                            && Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter(&hit, &face->normal_08, center, extents, filter)) {
                            best = face;
                            Sub(&d, &hit, center);
                            r = Length(&d);
                            Copy(out, &hit);
                        }
                    }
                }
            }
        }
    }
    if (best != 0) {
        *dist = r;
        Copy(normal, &best->normal_08);
        *tag = best->tag_48;
        return 1;
    }
    return 0;
}
