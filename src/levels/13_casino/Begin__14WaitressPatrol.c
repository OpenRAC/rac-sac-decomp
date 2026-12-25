/* Begin__14WaitressPatrol -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the patrol. After a hit the waitress walks again from the first point
 * of her path, one unit along its first segment.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct CurvePoint {
    VEC3 pos;    /* 0x0 */
    float *data; /* 0xC */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points; /* 0x4 */
} Curve;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
} Moby;

typedef struct EnemyPatrolConfig {
    unsigned int anim; /* 0x0 */
} EnemyPatrolConfig;

typedef struct PatrolData {
    VEC3 target;         /* 0x00 */
    float field_0C;      /* 0x0C */
    unsigned char point; /* 0x10 */
} PatrolData;

typedef struct StateContext {
    char pad_00[0xC];
    PatrolData *data; /* 0x0C */
    Moby *moby;       /* 0x10 */
} StateContext;

typedef struct WaitressPatrol {
    char pad_00[4];
    StateContext *context; /* 0x04 */
    char pad_08[4];
    const EnemyPatrolConfig *config; /* 0x0C */
    const Curve *curve;              /* 0x10 */
    char pad_14[0x18];
    unsigned char wasHit; /* 0x2C */
} WaitressPatrol;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Begin__11EnemyPatrol(void *self);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return;
    inv = length / sqrtf(len2);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void Begin__14WaitressPatrol(WaitressPatrol *self)
{
    StateContext *context = self->context;
    Moby *moby = context->moby;

    if (self->wasHit) {
        PatrolData *data = context->data;
        VEC3 direction;

        Subtract(&direction, &self->curve->points[1].pos, &self->curve->points[0].pos);
        SetLength(&direction, 1.0f);
        Add(&data->target, &self->curve->points[0].pos, &direction);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
        data->field_0C = 0.0f;
        data->point = 0;
    } else {
        Begin__11EnemyPatrol(self);
    }
    moby->phase = 0;
}
