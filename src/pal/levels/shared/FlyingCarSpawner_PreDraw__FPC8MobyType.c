/* FlyingCarSpawner_PreDraw__FPC8MobyType -- 596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Every fifth frame or later, notes for each lane of each active spawner whether its
 * start is in view and near the camera, and counts the cars on the lanes.
 *
 * The result of the visibility and distance test is kept in a flag that is tested
 * again right after it is set, as the original does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Cubic3D {
    float coef[12];
} Cubic3D;

typedef struct SpawnerParams {
    char pad_00[0x8];
    float range;                    /* 0x08 */
} SpawnerParams;

typedef struct SpawnerState {
    unsigned int frames;            /* 0x00 */
    char pad_04[0x48];
    int laneCount;                  /* 0x4C */
    int carCount;                   /* 0x50 */
    Cubic3D *lanes;                 /* 0x54 */
    unsigned char *laneFlags;       /* 0x58 */
    char *laneCars;                 /* 0x5C */
} SpawnerState;

typedef struct Moby {
    char pad_00[0x54];
    SpawnerParams *params;          /* 0x54 */
    SpawnerState *state;            /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern unsigned char g_cam_HasBeenUpdated;
extern VEC3 D_L01_002D5B88;

extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);
extern void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(VEC3 *out, const Cubic3D *cubic, float t);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 d;

    Subtract(&d, a, b);
    return LengthSquared(&d);
}

static __inline__ float Reciprocal(float x)
{
    return 1.0f / x;
}

void FlyingCarSpawner_PreDraw__FPC8MobyType(const MobyType *type)
{
    Moby *first = type->mobys;
    Moby *end = first + type->numMobys;
    Moby *moby;
    Moby *next;
    VEC3 camera = {0.0f, 0.0f, 0.0f};

    if (g_cam_HasBeenUpdated)
        Copy(&camera, &D_L01_002D5B88);
    for (moby = first; moby != end; moby = next) {
        next = moby + 1;
        if (moby->flags & 1) {
            SpawnerState *state = moby->state;
            SpawnerParams *params = moby->params;

            if (state->frames >= 5) {
                float range = params->range;
                float invRange = Reciprocal(range);
                unsigned int i;

                state->frames = 0;
                state->carCount = 0;
                for (i = 0; i < state->laneCount; i++) {
                    VEC3 start;
                    float distance;
                    int near = 0;

                    MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(&start, &state->lanes[i], 0.0f);
                    distance = DistanceSquared(&camera, &start);
                    if (DISPLAY_IsSphereVisible__FPC4VEC3f(&start, distance * 15.0f * invRange) && distance < range)
                        near = 1;
                    if (near) {
                        if (state->laneFlags[i] & 8)
                            state->laneFlags[i] = 0x10;
                        else if ((state->laneFlags[i] & 0x18) == 0)
                            state->laneFlags[i] = 8;
                    } else {
                        if ((state->laneFlags[i] & 7) == 0)
                            state->laneFlags[i] = 3;
                        else if (--state->laneFlags[i] == 0)
                            state->laneFlags[i] = 1;
                    }
                    state->carCount += state->laneCars[i];
                }
            }
        }
    }
}
