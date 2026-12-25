/* ConveyorBelt_Update__FP4Mobyf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries the player along the belt: finds the belt segment the player stands on
 * and adds the belt speed along its direction to the player's push vector.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BeltPoint {
    VEC3 pos;                       /* 0x00 */
    float unk_0C;                   /* 0x0C */
} BeltPoint;

typedef struct BeltPath {
    int unk_00;                     /* 0x00 */
    BeltPoint *points;              /* 0x04 */
} BeltPath;

typedef struct ConveyorBeltParams {
    BeltPath *path;                 /* 0x00 */
    float speed;                    /* 0x04 */
    float radiusSq;                 /* 0x08 */
} ConveyorBeltParams;

typedef struct BeltSegment {
    VEC3 dir;                       /* 0x00 */
    float length;                   /* 0x0C */
} BeltSegment;

typedef struct ConveyorBeltState {
    BeltSegment segments[32];       /* 0x000 */
    unsigned int segmentCount;      /* 0x200 */
} ConveyorBeltState;

typedef struct Moby {
    char pad_00[0x54];
    ConveyorBeltParams *params;     /* 0x54 */
    ConveyorBeltState *state;       /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x1ED];
    unsigned char onGround;         /* 0x229 */
    char pad_22A[0xE];
    float groundDistance;           /* 0x238 */
    char pad_23C[0x8C];
    VEC3 push;                      /* 0x2C8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);

static __inline__ int IsNearZero(float value, float epsilon)
{
    return __builtin_fabsf(value) <= epsilon;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ const VEC3 *PointAt(const BeltPath *path, unsigned int i)
{
    return &path->points[i].pos;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float scale = length / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

void ConveyorBelt_Update__FP4Mobyf(Moby *moby, float dt)
{
    PLAYER *player = g_pActivePlayer;
    ConveyorBeltParams *params = moby->params;
    ConveyorBeltState *state = moby->state;

    if (player->onGround) {
        unsigned char near = IsNearZero(player->groundDistance, 0.1f);

        if (near) {
            const VEC3 *pos = &player->pos;
            BeltPath *path = params->path;
            unsigned int i;

            for (i = 0; i < state->segmentCount; i++) {
                BeltSegment *segment = &state->segments[i];
                VEC3 delta;
                VEC3 offset;
                VEC3 velocity;
                float along;

                Sub(&delta, pos, PointAt(path, i));
                along = Dot(&delta, &segment->dir);
                if (along > segment->length)
                    continue;
                if (along < 0.0f) {
                    if (i == 0)
                        continue;
                    if (delta.x * delta.x + delta.z * delta.z > params->radiusSq)
                        continue;
                }
                AddScaled(&offset, &delta, &segment->dir, -along);
                if (__builtin_fabsf(offset.y) > 0.1f)
                    continue;
                if (offset.x * offset.x + offset.z * offset.z <= params->radiusSq) {
                    SetLength(&velocity, &segment->dir, params->speed);
                    Add(&player->push, &velocity);
                    break;
                }
            }
        }
    }
}
