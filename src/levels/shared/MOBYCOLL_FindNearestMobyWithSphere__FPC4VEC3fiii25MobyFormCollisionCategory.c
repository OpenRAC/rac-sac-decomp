/* MOBYCOLL_FindNearestMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategory -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the mobys whose grid cells touch the sphere's bounding box and
 * returns the one nearest the centre within the radius whose class
 * collision category is enabled in the mask.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad00[0x4B];
    unsigned char cat;      /* 0x4B */
} MobyClass;

typedef struct {
    char pad00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad3C[4];
    MobyClass *pClass;      /* 0x40 */
} Moby;

typedef struct {
    int pad;
    Moby *moby;             /* 0x04 */
} Rec;

typedef struct {
    char pad[0x68];
} WorldGrid;

typedef struct {
    float mn[4];
    float mx[4];
    char pad20[16];
} Box;

extern WorldGrid G_dynaGrid[2];
extern Rec **g_dynaGridResults;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Rec **dst, WorldGrid *grid, float *mn, float *mx, int a, int b);

static __inline__ Rec **Gather(float *lo, float *hi, int a, int b)
{
    Rec **cur = g_dynaGridResults;
    WorldGrid *e = G_dynaGrid;

    do {
        cur += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cur, e, lo, hi, a, b);
        e++;
    } while (e < G_dynaGrid + 2);
    return cur;
}

Moby *MOBYCOLL_FindNearestMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategory(VEC3 *c, float r, int a, int b, int mask, int category)
{
    Box box;
    Rec **cur;
    Rec **p;
    Rec **end;
    Rec **list;
    int n;
    Moby *best;
    Moby *o;
    VEC3 *q;
    float best2;
    float d2;
    float dx;
    float dy;
    float dz;

    best = 0;
    best2 = r * r;
    box.mn[0] = c->x - r;
    box.mn[1] = c->y - r;
    box.mn[2] = c->z - r;
    box.mx[0] = c->x + r;
    box.mx[1] = c->y + r;
    box.mx[2] = c->z + r;
    cur = Gather(box.mn, box.mx, a, b);
    list = g_dynaGridResults;
    n = cur - list;
    p = list;
    end = list + n;
    if (p != end) {
        do {
            o = (*p)->moby;
            p++;
            if ((((mask >> o->pClass->cat) ^ 1) & 1) == 0) {
                q = &o->pos;
                dx = q->x - c->x;
                dy = q->y - c->y;
                dz = q->z - c->z;
                d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < best2) {
                    best = o;
                    best2 = d2;
                }
            }
        } while (p != end);
    }
    return best;
}
