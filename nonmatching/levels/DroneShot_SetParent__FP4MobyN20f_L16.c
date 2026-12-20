/* DroneShot_SetParent__FP4MobyN20f -- 236 bytes. LEVEL16.REL 0x0E1F18 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 5 of 59 words differ.
 * The prologue differs: the compiled code saves the float callee register
 * before the general registers and copies the float argument early, while
 * retail saves the first general register, copies the pointer argument,
 * then handles the float. A branch over the else path also lands on the
 * join store instead of on the hazard no-op before it, one word off.
 * Mismatch class: prologue ordering and branch target placement.
 *
 * Stores the shot's parent and target, scales its speed by the projectile
 * speed coefficient, probes a line segment along its direction and records
 * the distance to the first hit, or a large value if nothing is hit.
 *
 * Reopen with the distance computed into one float local and stored once
 * after the if/else, since a single join store may place the hazard no-op
 * where the retail branch expects it.
 */
/* LEVEL_03:0x163568 -- sets up a movement probe along an object direction and stores the hit distance. */
/* Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_163568.c. */
typedef struct { float x, y, z; } Vec3;
typedef struct { int pad0; void *a; float dist; int pad0C; void *b; float speed; } State;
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

void DroneShot_SetParent__FP4MobyN20f(Obj *self, void *a, void *b, float scale)
{
    State *st = self->st;
    Vec3 vs[3];
    float t;
    st->a = a;
    st->b = b;
    st->speed = scale * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    scale *= 5.0f;
    Copy3(&vs[0], &self->pos);
    Scale3(&vs[2], &self->dir, scale);
    Add3(&vs[1], &vs[2], &vs[0]);

    t = 0.0f;
    if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&vs[0], &t) != -1)
        st->dist = t * scale;
    else
        st->dist = 100000.0f;
}
