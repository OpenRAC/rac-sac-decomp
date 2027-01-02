/* NefariousBomb_Fire__FP4MobyP4VEC3T1 -- 336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches the bomb from one point to another: works out the flat speed and the
 * upward speed that let it fall on the target, and starts its flight.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BombData {
    VEC3 velocity;                          /* 0x00 */
    VEC3 target;                            /* 0x0C */
} BombData;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    BombData *data;                         /* 0x58 */
} Moby;

#define BOMB_SPEED (20.0f * (1.0f / 25.0f))
#define BOMB_GRAVITY (20.0f * (1.0f / 25.0f) * (1.0f / 25.0f))

extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives the vector a flat length of one; returns the length it had. */
static __inline__ float NormalizeXZ(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (scale < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

void NefariousBomb_Fire__FP4MobyP4VEC3T1(Moby *moby, VEC3 *start, VEC3 *end)
{
    BombData *data = moby->data;
    float distance;
    float time;

    Copy(&data->target, end);
    Sub(&data->velocity, end, start);
    distance = NormalizeXZ(&data->velocity);
    time = distance / BOMB_SPEED;
    data->velocity.x *= BOMB_SPEED;
    data->velocity.z *= BOMB_SPEED;
    data->velocity.y = data->velocity.y / time + time * (0.5f * BOMB_GRAVITY) - 0.5f * BOMB_GRAVITY;
    moby->mode = 1;
}
