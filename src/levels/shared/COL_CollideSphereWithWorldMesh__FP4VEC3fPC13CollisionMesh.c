/* COL_CollideSphereWithWorldMesh__FP4VEC3fPC13CollisionMesh -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a sphere out of every triangle of a collision mesh that it touches. The grid cells
 * overlapped by the sphere are searched, and each contact moves the center along the line to
 * the nearest point, or along the triangle normal when the two coincide. Returns 1 if there
 * was a contact.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_113E90.c, the sphere query of the same family.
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
extern float sqrtf(float x);

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

int COL_CollideSphereWithWorldMesh__FP4VEC3fPC13CollisionMesh(Vec3 *center, float r, Grid *grid)
{
    Vec3 lo;
    Vec3 hi;
    Vec3 out;
    Vec3 d;
    int i0, i1, istep;
    int j0, j1, jstep;
    int k0, k1;
    int i, j, k;
    int n, q;
    int hit;
    Face *faces;
    Vec3 *verts;
    unsigned short *counts;
    unsigned short **lists;
    unsigned short *list;
    Face *face;
    float lenSq;

    Set(&lo, center->x - r, center->y - r, center->z - r);
    Set(&hi, center->x + r, center->y + r, center->z + r);
    if (!COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&i0, &i1, &istep, &j0, &j1, &jstep, &k0, &k1, grid, &lo, &hi)) {
        return 0;
    }
    hit = 0;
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
                    if (COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(&out, face, verts, center, r)) {
                        hit = 1;
                        Sub(&d, &out, center);
                        lenSq = LengthSq(&d);
                        if (lenSq > 1.00000011e-06f) {
                            AddScaled(center, center, &d, 1.0f - r * (1.0f / sqrtf(lenSq)));
                        } else {
                            AddScaled(center, center, &face->normal_08, r);
                        }
                    }
                }
            }
        }
    }
    return hit;
}
