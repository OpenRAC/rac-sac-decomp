/* VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig -- 768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drives an enemy vehicle toward a point: turns it at most as far as its settings allow, matches its
 * speed to that of Clank's vehicle so that it keeps its place ahead or behind, and moves it. Far from
 * the point it follows the point, close to it it takes the wanted turn.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

static __inline__ float Dot3(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length3(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

extern float atan2f(float y, float x);
extern float __builtin_fabsf(float x);
typedef struct VehicleConfig VehicleConfig;

typedef struct Vehicle {
    VEC3 up;                                /* 0x00 */
    VEC3 groundUp;                          /* 0x0C */
    char pad_18[6];
    unsigned char onGround;                 /* 0x1E */
    char pad_1F;
    float turn;                             /* 0x20 */
} Vehicle;

typedef struct VehicleEnemyConfig {
    float speedRange;                       /* 0x00 */
    float speedDistance;                    /* 0x04 */
    float farDistance;                      /* 0x08 */
    float nearDistance;                     /* 0x0C */
    float maxTurn;                          /* 0x10 */
    const VehicleConfig *vehicle;           /* 0x14 */
} VehicleEnemyConfig;

typedef struct Axes {
    VEC3 left;
    VEC3 up;
    VEC3 forward;
} Axes;

extern Moby *g_cvPMoby;
extern void VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(Vehicle **vehicle, Moby *moby);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *forward, const VEC3 *up);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *moby);
extern void Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(Vehicle *vehicle, float speed, const VehicleConfig *config);
extern void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *moby, VEC3 *move, float turn, const VehicleConfig *config);

static __inline__ const float *MinRef(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float MinValue(float a, float b)
{
    return *MinRef(&a, &b);
}

/* Builds the axes that look along the ground with a given up direction. */
static __inline__ void SetUp(Axes *out, const VEC3 *up)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&out->left, &out->forward, up);
    Copy3(&out->up, up);
}

/* Keeps a value between a limit and its opposite. */
static __inline__ float ClampBoth(float x, float limit)
{
    float low = x - limit + __builtin_fabsf(limit + x);
    float high = limit + limit;

    return (low + high - __builtin_fabsf(high - low)) * 0.25f;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

/* How much of the turn toward the point to use at a distance from it. */
static __inline__ float TurnPart(float distance, const VehicleEnemyConfig *config)
{
    float part = MinValue((distance - config->nearDistance) / (config->farDistance - config->nearDistance), 1.0f);

    part *= part;
    return part;
}

/* Takes the wanted turn close to the point and the turn toward it far from it. */
static __inline__ void BlendTurn(float *out, float turnToTarget, float wantedTurn, float distance,
    const VehicleEnemyConfig *config)
{
    if (distance <= config->nearDistance) {
        *out = wantedTurn;
        return;
    }
    *out = Lerp(wantedTurn, turnToTarget, TurnPart(distance, config));
}

void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *self, VEC3 *move, const VEC3 *target,
    float wantedTurn, int followTarget, const VehicleEnemyConfig *config)
{
    VEC3 toTarget;
    Axes axes;
    VEC2 local;
    Moby *player = g_cvPMoby;
    Vehicle *vehicle;
    float distance;
    float turnToTarget;
    float turn;
    float speed;
    float part;
    float fast;
    float slow;
    float newSpeed;

    VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(&vehicle, self);
    Sub3(&toTarget, target, POS(self));
    SetUp(&axes, &vehicle->up);
    local.x = Dot3(&axes.left, &toTarget);
    local.y = Dot3(&axes.forward, &toTarget);
    turn = atan2f(local.x, __builtin_fabsf(local.y));
    turn = ClampBoth(turn, config->maxTurn);
    turnToTarget = turn;
    distance = Length3(&toTarget);
    speed = ClankVehicle_GetSpeed__FPC4Moby(player);
    slow = speed * (1.0f - config->speedRange);
    fast = speed * (config->speedRange + 1.0f);
    part = MinValue(distance / config->speedDistance, 1.0f);
    newSpeed = (local.y >= 0.0f ? fast - speed : slow - speed) * part + speed;
    Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(vehicle, newSpeed, config->vehicle);
    if (!vehicle->onGround) {
        turn = vehicle->turn;
    } else if (!followTarget) {
        BlendTurn(&turn, turnToTarget, wantedTurn, distance, config);
    }
    Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(self, move, turn, config->vehicle);
}
