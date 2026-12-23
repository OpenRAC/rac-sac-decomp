/* DroneShot_SetParent__FP4MobyN20f -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the shot's parent and target, scales its speed, and probes along
 * its direction to record the distance to the first hit.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_163568.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct DroneShotState {
    int unk_00;
    Moby *parent;               /* 0x04 */
    float distance;             /* 0x08 */
    int unk_0C;
    Moby *target;               /* 0x10 */
    float speed;                /* 0x14 */
} DroneShotState;

struct Moby {
    char pad_00[0x20];
    VEC3 dir;                   /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    DroneShotState *state;      /* 0x54 */
};

typedef struct LineSegment {
    VEC3 start;
    VEC3 end;
    VEC3 delta;
} LineSegment;

extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(const LineSegment *line, float *t);

static inline void Copy3(VEC3 *d, VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale3(VEC3 *d, VEC3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void Add3(VEC3 *d, VEC3 *a, VEC3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

void DroneShot_SetParent__FP4MobyN20f(Moby *self, Moby *parent, Moby *target, float scale)
{
    DroneShotState *state = self->state;
    LineSegment line;
    float t;

    state->parent = parent;
    state->target = target;
    state->speed = scale * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    scale *= 5.0f;
    Copy3(&line.start, &self->pos);
    Scale3(&line.delta, &self->dir, scale);
    Add3(&line.end, &line.delta, &line.start);

    t = 0.0f;
    if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&line, &t) != -1)
        state->distance = t * scale;
    else
        state->distance = 100000.0f;
}
