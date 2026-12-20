/* MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory -- 492 bytes. LEVEL1.REL 0x029D40 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 24 of 123 words differ.
 * Under the default profile the saved-register prologue and the grid
 * address materialization differ, and the module relocations do not line
 * up. Under the alternative divide-padding profile all code matches except
 * the two spilled argument slots, which sit one word lower in the attempt
 * than in retail, so this is a stack-slot layout difference that points to
 * an extra spilled temporary in retail.
 *
 * Collects mobys whose grid cells overlap a sphere's bounding box, keeps up
 * to a maximum number that are inside the radius and whose class category
 * bit is enabled in a mask, then sorts them by distance and returns the
 * count.
 *
 * Reopen with a form that adds one extra spilled value to the frame (a
 * hoisted temporary alive across the sort or gather call), and check how
 * the sibling sphere-search function's frame is built, since it shows the
 * same one-word shift.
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
    Moby *moby;             /* 0x00 */
    float dist2;            /* 0x04 */
} MobyCollResult;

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
} Box;

extern WorldGrid G_dynaGrid[2];
extern Rec **g_dynaGridResults;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Rec **dst, WorldGrid *grid, float *mn, float *mx, int a, int b);
extern int D_L01_00029CE8(const void *a, const void *b);
extern void qsort(void *base, unsigned int n, unsigned int size, int (*cmp)(const void *, const void *));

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

int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(MobyCollResult *out, int max, VEC3 *c, float r, int a, int b, int mask)
{
    Box box;
    Rec **cur;
    Rec **p;
    Rec **end;
    Rec **list;
    int n;
    int cnt;
    Moby *o;
    VEC3 *q;
    float d2;
    float dx;
    float dy;
    float dz;

    n = 0;
    box.mn[0] = c->x - r;
    box.mn[1] = c->y - r;
    box.mn[2] = c->z - r;
    box.mx[0] = c->x + r;
    box.mx[1] = c->y + r;
    box.mx[2] = c->z + r;
    cur = Gather(box.mn, box.mx, a, b);
    list = g_dynaGridResults;
    cnt = cur - list;
    p = list;
    end = list + cnt;
    if (p != end) {
        do {
            o = (*p)->moby;
            if ((((mask >> o->pClass->cat) ^ 1) & 1) == 0) {
                q = &o->pos;
                dx = q->x - c->x;
                dy = q->y - c->y;
                dz = q->z - c->z;
                d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < r * r) {
                    out[n].moby = o;
                    out[n].dist2 = d2;
                    n++;
                    if (n == max) {
                        break;
                    }
                }
            }
        } while (++p != end);
    }
    qsort(out, n, 8, D_L01_00029CE8);
    return n;
}
