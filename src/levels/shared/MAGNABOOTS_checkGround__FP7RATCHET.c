/* MAGNABOOTS_checkGround__FP7RATCHET -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Probes the ground below the Magnaboots ratchet: remembers the previous
 * surface, runs the ground collision query, and on a hit records the surface
 * and its height and copies the contact position and normal back.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0559B8.c.
 */
typedef struct {
    float x, y, z, w;
} V4;

typedef struct CollSurfaceInfo CollSurfaceInfo;
typedef int PLR_FALL_STATUS;

typedef struct {
    char pad0[0x34];
    float f34;
} Surf;

typedef struct {
    V4 p;
    Surf *surf;
    int kind;
} Hit;

typedef struct {
    char pad0[0x30];
    V4 pos;              /* 0x30 */
    char pad40[0x1EC - 0x40];
    V4 probe;            /* 0x1EC */
    V4 up;               /* 0x1FC */
    char pad20C[0x22C - 0x20C];
    Surf *cur;           /* 0x22C */
    Surf *prev;          /* 0x230 */
    float height;        /* 0x234 */
} Obj;

static __inline__ void Copy3(V4 *d, V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Copy4(V4 *d, V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void ToDir(V4 *d, V4 *s)
{
    Copy3(d, s);
    d->w = 0;
}

extern int MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS(V4 *pos, V4 *probe, V4 *out, CollSurfaceInfo *info, float a, float b, float c, PLR_FALL_STATUS *flag);
extern int MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1(Obj *o, int r, int flag);

void MAGNABOOTS_checkGround__FP7RATCHET(Obj *o)
{
    V4 v;
    Hit h;
    PLR_FALL_STATUS flag;
    int r;

    if (o->cur) {
        o->prev = o->cur;
    }
    o->cur = 0;
    r = MAGNABOOTS_CheckGroundCollNormal__FP4VEC4N20P15CollSurfaceInfofffP15PLR_FALL_STATUS(&o->pos, &o->probe, &v, (CollSurfaceInfo *)&h, 0.5f, 1.0f, 3.0f, &flag);
    if (r == 0) {
        if (h.kind == 2) {
            o->cur = h.surf;
            o->height = h.surf->f34;
        }
    }
    MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1(o, r, flag);
    if (r == 0) {
        Copy4(&o->pos, &v);
        ToDir(&o->up, &h.p);
    }
}
