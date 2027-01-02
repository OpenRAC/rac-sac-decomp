/* Update__11EnemyPatrolf -- 724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks the patrolling enemy along its path. At a point that asks for it, the
 * enemy stands still: for a random time, for the time given there, or until a
 * common clock reaches the phase given there. The plain wait is set in two
 * branches with the same body, as in the original code.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

/* Master of a group of enemies whose patrols keep the same time. */
typedef struct PatrolClock {
    char pad_00[0x190];
    int frame;              /* 0x190 */
} PatrolClock;

typedef struct Moby {
    MATRIX4 mat;
    char pad_40[0x18];
    PatrolClock *vars;      /* 0x58 */
} Moby;

/* Where the patrolling enemy goes and how long it still waits. */
typedef struct PatrolState {
    VEC3 target;            /* 0x00 */
    float wait;             /* 0x0C */
    unsigned char point;    /* 0x10 */
} PatrolState;

typedef struct StateOwner {
    char pad_00[0xC];
    PatrolState *data;      /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

/* Stop at a point of the path, in seconds. */
typedef struct PatrolStop {
    float time;             /* 0x00, or the length of the common cycle */
    float phase;            /* 0x04, negative without a cycle */
} PatrolStop;

typedef struct CurvePoint {
    VEC3 pos;
    const PatrolStop *stop; /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;
    CurvePoint *points;     /* 0x04 */
    char pad_08[0xE];
    unsigned char dataKind; /* 0x16 */
} Curve;

typedef struct EnemyPatrolConfig {
    unsigned int walkAnim;  /* 0x00 */
    unsigned int waitAnim;  /* 0x04 */
    float slowRange;        /* 0x08 */
    float speed;            /* 0x0C */
    float minWait;          /* 0x10 */
    float maxWait;          /* 0x14 */
} EnemyPatrolConfig;

struct EnemyPatrol;
typedef struct Method { short offset, pad_02; void (*call)(void *self); } Method;

typedef struct EnemyPatrolTable {
    char pad_00[0x78];
    Method pointReached;    /* 0x78 */
    Method goToPoint;       /* 0x80 */
} EnemyPatrolTable;

typedef struct EnemyPatrol {
    int pad_00;
    StateOwner *owner;      /* 0x04 */
    const EnemyPatrolTable *table; /* 0x08 */
    const EnemyPatrolConfig *config; /* 0x0C */
    Curve *path;            /* 0x10 */
    Moby *leader;           /* 0x14 */
} EnemyPatrol;

extern int rand(void);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *target, const Curve *curve, unsigned char *point, float distance, int loop, VEC3 *direction, float *along, int forward);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * (1.0f / 2147483648.0f));
}

void Update__11EnemyPatrolf(EnemyPatrol *self, float time)
{
    PatrolState *state = self->owner->data;
    Moby *moby = self->owner->moby;
    float distance;

    state->wait -= 1.0f / 25.0f;
    if (state->wait >= 0.0f)
        return;
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != self->config->walkAnim)
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->owner->moby, self->config->walkAnim, 0.125f, 0, 1, 0.0f);
    distance = DistanceSquared(&state->target, &self->owner->moby->mat.pos);
    if (distance < 4.0f) {
        const PatrolStop *stop;
        unsigned char last;
        float step;

        if (distance <= self->config->slowRange)
            step = self->config->speed * 2.0f;
        else
            step = self->config->speed;
        last = state->point;
        if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&state->target, self->path, &state->point, step, 1, 0, 0, 1))
            self->table->pointReached.call((char *)self + self->table->pointReached.offset);
        self->table->goToPoint.call((char *)self + self->table->goToPoint.offset);
        stop = self->path->points[state->point].stop;
        if (last != state->point && stop) {
            float duration;

            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->waitAnim, 0.125f, 0, 1, 0.0f);
            duration = stop->time;
            if (duration <= 0.0f) {
                state->wait = RandomRange(self->config->minWait, self->config->maxWait);
            } else if (self->path->dataKind == 2 && stop->phase >= 0.0f) {
                if (self->leader) {
                    int cycle = duration * 25.0f;
                    int left = (int)(stop->phase * 25.0f) - self->leader->vars->frame % cycle;

                    if (left < 0)
                        left += cycle;
                    state->wait = left * (1.0f / 25.0f);
                } else {
                    state->wait = duration;
                }
            } else {
                state->wait = duration;
            }
        }
    } else {
        self->table->goToPoint.call((char *)self + self->table->goToPoint.offset);
    }
}
