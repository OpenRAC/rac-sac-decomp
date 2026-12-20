/* MOBYCOLL_CompressSnowmanByWorldMesh__FPC4VEC3T0fffT0T0PC13CollisionMeshi -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the grid cells around a box and keeps the smallest result of the per-triangle snowman compression test.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01DE20.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ColFileTriangle {
    char pad_00[0x48];
    unsigned short f_48;
} ColFileTriangle;

typedef struct CollisionMesh {
    char pad_00[8];
    VEC3 *f_08;
    char *recs;
    unsigned short *cnt;
    unsigned short **lists;
} CollisionMesh;

extern int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *a, int *b, int *c, int *d, int *e, int *f, int *g, int *h, const CollisionMesh *gr, const VEC3 *p, const VEC3 *q);
extern float MOBYCOLL_CompressSnowmanByTriangle__FPC4VEC3T0fffPC15ColFileTriangleT0(const VEC3 *a, const VEC3 *b, float lim, float g, float h, const ColFileTriangle *r, const VEC3 *f08);

float MOBYCOLL_CompressSnowmanByWorldMesh__FPC4VEC3T0fffT0T0PC13CollisionMeshi(const VEC3 *a, const VEC3 *b, float lim, float g, float h, const VEC3 *p, const VEC3 *q, const CollisionMesh *gr, int mask)
{
    int x0;
    int x1;
    int xs;
    int y0;
    int y1;
    int ys;
    int z0;
    int z1;
    int x;
    int y;
    int z;
    int k;
    int n;
    unsigned short *lst;
    ColFileTriangle *r;
    char *recs;
    unsigned short *cnt;
    unsigned short **lists;
    VEC3 *f08;

    if (COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&x0, &x1, &xs, &y0, &y1, &ys, &z0, &z1, gr, p, q)) {
        recs = gr->recs;
        f08 = gr->f_08;
        for (x = x0; x != x1; x += xs) {
            for (y = y0; y != y1; y += ys) {
                cnt = gr->cnt + (x + y);
                lists = gr->lists + (x + y);
                for (z = z0; z != z1; z++) {
                    n = cnt[z];
                    lst = lists[z];
                    for (k = 0; k < n; k++) {
                        r = (ColFileTriangle *)(recs + lst[k] * 0x4C);
                        if (!(r->f_48 & mask)) {
                            lim = MOBYCOLL_CompressSnowmanByTriangle__FPC4VEC3T0fffPC15ColFileTriangleT0(a, b, lim, g, h, r, f08);
                            if (lim < 9.765625e-4f) {
                                goto out;
                            }
                        }
                    }
                }
            }
        }
    }
out:
    return lim;
}
