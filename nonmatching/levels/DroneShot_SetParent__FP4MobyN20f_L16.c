/* DroneShot_SetParent__FP4MobyN20f -- 236 bytes. LEVEL16.REL:0x0E1F18 (1 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x0E1F1C (236 bytes linked)
 *
 * Ported from src/levels/03_kalidon/LEVEL_03_163568.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { int pad0; int a; float dist; int pad0C; int b; float speed; } State;
typedef struct { char pad0[0x20]; Vec3 dir; int pad2C; Vec3 pos; char pad3C[0x18]; State *st; } Obj;
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(Vec3 *p, float *t);
static inline void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void Add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

void DroneShot_SetParent__FP4MobyN20f(Obj *o, int a, int b, float scale)
{
    State *st = o->st;
    Vec3 vs[3];
    float t;
    st->a = a;
    st->b = b;
    st->speed = scale * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    scale *= 5.0f;
    Copy3(&vs[0], &o->pos);
    Scale3(&vs[2], &o->dir, scale);
    Add3(&vs[1], &vs[2], &vs[0]);

    t = 0.0f;
    if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&vs[0], &t) != -1)
        st->dist = t * scale;
    else
        st->dist = 100000.0f;
}
