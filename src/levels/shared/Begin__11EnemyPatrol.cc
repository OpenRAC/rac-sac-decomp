/* Begin__11EnemyPatrol -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a patrol: takes the point of the path to go to and plays the walk animation. When the
 * path wants the closest point, the closest one in front of the enemy is preferred to the
 * closest one of all; otherwise the enemy goes to the place one unit past the first point.
 *
 * The distance to the closest point is compared with the square of one unit more than its own
 * root, which works the root out twice and never fails; the distance to the point in front is
 * not compared.
 */

struct VEC3 {
    float x;
    float y;
    float z;
};

struct MATRIX4 {
    VEC3 left;
    float lw;
    VEC3 up;
    float uw;
    VEC3 at;                                /* 0x20 */
    float aw;
    VEC3 pos;                               /* 0x30 */
    float pw;
};

struct Moby {
    MATRIX4 mat;                            /* 0x00 */
};

/* Where the patrolling enemy goes and how long it still waits. */
struct PatrolState {
    VEC3 target;                            /* 0x00 */
    float wait;                             /* 0x0C */
    unsigned char point;                    /* 0x10 */
};

struct StateOwner {
    char pad_00[0xC];
    PatrolState *data;                      /* 0x0C */
    Moby *moby;                             /* 0x10 */
};

struct CurvePoint {
    VEC3 pos;                               /* 0x00 */
    const void *stop;                       /* 0x0C */
};

struct Curve {
    int count;                              /* 0x00 */
    CurvePoint *points;                     /* 0x04 */
    int closest;                            /* 0x08 */
};

struct EnemyPatrolConfig {
    unsigned int walkAnim;                  /* 0x00 */
};

struct EnemyPatrol {
    int pad_00;
    StateOwner *owner;                      /* 0x04 */
    const void *table;                      /* 0x08 */
    const EnemyPatrolConfig *config;        /* 0x0C */
    Curve *path;                            /* 0x10 */
};

extern "C" {
float sqrtf(float x);
int GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(VEC3 *out, Curve *path,
    const VEC3 *point, const VEC3 *direction, float *bestDistSq, int *segment, float *fraction);
void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern "C" void Begin__11EnemyPatrol(EnemyPatrol *self);
}

#define SQUARE(x) ((x) * (x))

static inline void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void SetLength(VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        float scale = length / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

extern "C" void Begin__11EnemyPatrol(EnemyPatrol *self)
{
    PatrolState *state = self->owner->data;
    Moby *moby = self->owner->moby;

    state->point = 0;
    if (self->path->closest) {
        VEC3 ahead;
        VEC3 nearest;
        float aheadDistance = 1.0e30f;
        int aheadSegment;
        float t;
        float distance;
        int segment;
        int found;

        found = GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(&ahead, self->path, &moby->mat.pos,
            &moby->mat.at, &aheadDistance, &aheadSegment, &t);
        distance = 1.0e30f;
        GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(&nearest, self->path, &moby->mat.pos, 0, &distance,
            &segment, &t);
        if (found && segment != aheadSegment && distance <= SQUARE(sqrtf(distance) + 1.0f)) {
            state->point = aheadSegment;
            Copy(&state->target, &ahead);
        } else {
            state->point = segment;
            Copy(&state->target, &nearest);
        }
    } else {
        VEC3 direction;

        Subtract(&direction, &self->path->points[1].pos, &self->path->points[0].pos);
        SetLength(&direction, 1.0f);
        Add(&state->target, &self->path->points[0].pos, &direction);
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->walkAnim, 0.125f, 0, 1, 0.0f);
    state->wait = 0.0f;
}
