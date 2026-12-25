/* PostAnimCallback__11NinjaAttackP4Moby -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When sparks are pending, makes ten electric arcs between the ninja's bone 26 and
 * points around it, placed with some randomness, each with a pickup trail particle
 * at that outer point. Then it sets the delay to one second and clears the request.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct NinjaAttackData {
    char pad_00[0xC];
    float sparkDelay;                       /* 0x0C */
    unsigned char sparkPending;             /* 0x10 */
} NinjaAttackData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaAttackData *data;                  /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaAttack {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaAttack;

typedef struct ElectricLineConfig ElectricLineConfig;
typedef struct GENPAR_GCS_PickupTrailConfig GENPAR_GCS_PickupTrailConfig;

/* One arc. */
typedef struct ElectricLineEmitParams {
    VEC3 end;                               /* 0x00 */
    VEC3 start;                             /* 0x0C */
    float scale;                            /* 0x18 */
} ElectricLineEmitParams;

typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

extern int D_L04_0028AB7C;
extern const ElectricLineConfig D_L04_002CE430;
extern int D_L04_0028AB80;
extern const GENPAR_GCS_PickupTrailConfig D_L04_0028AC20;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(int system, ElectricLineEmitParams *params, const ElectricLineConfig *config, Moby *moby);
extern void GENPAR_GCS_PickupTrailEmit__FiPC28GENPAR_GCS_PickupTrailConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_GCS_PickupTrailConfig *config, const GENPAR_PointVolume *volume, int count, float time, float timeStep);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* An angle between zero and two times the given one. */
static __inline__ float RandomTurn(float half)
{
    return (float)rand() * (1.0f / 2147483648.0f) * 2.0f * half;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* The point at the given distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *origin, const VEC3 *direction, float distance)
{
    out->x = origin->x + direction->x * distance;
    out->y = origin->y + direction->y * distance;
    out->z = origin->z + direction->z * distance;
}

/* Turns the direction at random about the vertical axis, then gives the point at
 * the given distance along it. */
static __inline__ void PointAround(VEC3 *out, const VEC3 *origin, VEC3 *direction, float distance)
{
    float turn = RandomTurn(3.14159274f);

    direction->x = cosf(turn);
    direction->z = sinf(turn);
    PointAlong(out, origin, direction, distance);
}

void PostAnimCallback__11NinjaAttackP4Moby(NinjaAttack *self, Moby *moby)
{
    NinjaAttackData *data = self->machine->data;

    if (data->sparkPending) {
        ElectricLineEmitParams params;
        float angle;
        unsigned int i;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &params.end, 26, 1, 0);
        angle = 0.0f;
        for (i = 0; i < 10; i++) {
            VEC3 direction;
            GENPAR_PointVolume volume;
            float tilt;

            tilt = angle + RandomRange(-0.3f, 0.3f);
            angle += 6.28318548f / 10.0f;
            direction.y = cosf(WrapAngle(tilt));
            PointAround(&params.start, &params.end, &direction, 0.25f);
            params.scale = 1.0f;
            ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(D_L04_0028AB7C, &params, &D_L04_002CE430, 0);
            CopyVec3(&volume.center, &params.start);
            GENPAR_GCS_PickupTrailEmit__FiPC28GENPAR_GCS_PickupTrailConfigPC18GENPAR_PointVolumeiff(D_L04_0028AB80, &D_L04_0028AC20, &volume, 1, 0.0f, 0.0f);
            angle = WrapAngle(angle);
        }
        data->sparkDelay = 1.0f;
        data->sparkPending = 0;
    }
}
