/* COL_CollideDownRayWithWorldMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMesh -- 832 bytes. LEVEL1.REL 0x18E880 (30 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: split expression steering:: 'bad =...|...; far = iz + 1 > g->nz;
 * if (far | bad)'.
 *
 * Walks the cells of a triangle grid below a point and reports the nearest
 * triangle, with a surface normal of at least the given minimum Y
 * component, whose plane and three edge planes contain the point; returns
 * its depth, normal and colour.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1144B0.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned char b[4];
} Colour4;

typedef struct PackedSurfaceInfo {
    Colour4 color;              /* 0x00 */
} PackedSurfaceInfo;

typedef struct {
    char pad0[8];
    VEC3 n;
    float d;
    float e0[4];
    float e1[4];
    float e2[4];
    Colour4 color;
} Tri;

typedef struct CollisionMesh {
    char pad0[0xC];
    Tri *tris;
    unsigned short *counts;
    unsigned short **lists;
    char pad_18[8];
    int nx;
    int ny;
    int nz;
    float cx;
    float cy;
    float cz;
    float x0;
    float y0;
    float z0;
} CollisionMesh;

extern float fabsf(float x);

static __inline__ void Copy3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

int COL_CollideDownRayWithWorldMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMesh(float *depth, VEC3 *normal, PackedSurfaceInfo *color, const VEC3 *pos, float min_normal_y, const CollisionMesh *g)
{
    float px, py, pz;
    float best, thr, step, rel, t, v, level;
    int ix, iy0, iy1, iz;
    int nx, ny;
    int i;
    int bad, far;
    unsigned short *cnt, *cnt_end;
    unsigned short **list;
    unsigned short *e, *e_end;
    Tri *hit;
    Tri *tri;
    Tri *tris;

    px = pos->x;
    py = pos->y;
    rel = py - g->y0;
    step = g->cy;
    pz = pos->z;
    best = *depth;
    nx = g->nx;
    ny = g->ny;
    ix = (int)((px - g->x0) / g->cx);
    iy0 = (int)(rel * (1.0f / step));
    iy1 = (int)((rel - best) * (1.0f / step));
    iz = (int)((pz - g->z0) / g->cz);
    thr = best * 0.5f;
    bad = (ix < 0) | (ix + 1 > nx) | (iy0 < 0) | (iy1 + 1 > ny) | (iz < 0);
    far = iz + 1 > g->nz;
    if (far | bad) {
        return 0;
    }
    if (iy0 > ny - 1) {
        iy0 = ny - 1;
    }
    if (iy1 < 0) {
        iy1 = 0;
    }
    hit = 0;
    tris = g->tris;
    i = iy0 * nx + ix + iz * nx * ny;
    cnt = g->counts + i;
    cnt_end = cnt - ((iy0 - iy1) * nx + nx);
    list = g->lists + i;
    level = py - (g->y0 + step * (float)iy0);
    for (; cnt != cnt_end; list -= nx) {
        e = *list;
        e_end = e + *cnt;
        if (e != e_end) {
            for (; e != e_end; e++) {
                tri = tris + *e;
                if (!(tri->n.y < min_normal_y) && !(fabsf(tri->n.y) < 0.0009765625f)) {
                    t = (px * tri->n.x + py * tri->n.y + pz * tri->n.z + tri->d) / tri->n.y;
                    if (!(thr < fabsf(t - thr))) {
                        v = py - t;
                        if (!(0.0f < px * tri->e0[0] + v * tri->e0[1] + pz * tri->e0[2] + tri->e0[3]) &&
                            !(0.0f < px * tri->e1[0] + v * tri->e1[1] + pz * tri->e1[2] + tri->e1[3]) &&
                            !(0.0f < px * tri->e2[0] + v * tri->e2[1] + pz * tri->e2[2] + tri->e2[3])) {
                            best = t;
                            hit = tri;
                            thr = best * 0.5f;
                        }
                    }
                }
            }
        }
        if (best < level) {
            break;
        }
        level += step;
        cnt -= nx;
    }
    if (hit != 0) {
        *depth = best;
        Copy3(normal, &hit->n);
        color->color = hit->color;
        return 1;
    }
    return 0;
}
