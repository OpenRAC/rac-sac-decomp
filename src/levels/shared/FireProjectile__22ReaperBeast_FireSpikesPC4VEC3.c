/* FireProjectile__22ReaperBeast_FireSpikesPC4VEC3 -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a volley of spikes from the beast's back; each one lands on the floor
 * at a random point of a circle around the target.
 * The offset on that circle has a zero height, which is still added. The w of
 * the end point is set to one and never read. The results of the floor clamp and
 * of the spawn are not used.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct {
    char pad_00[0x4C];
    unsigned int numSpikes;     /* 0x4C */
    int unk_50;
    float spread;               /* 0x54 */
    float flightTime;           /* 0x58 */
} ReaperBeastParams;

typedef struct {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    ReaperBeastParams *params;  /* 0x54 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} ReaperBeast_FireSpikes;

extern const VEC3 D_L03_002D58F0[];

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int rand(void);
extern float sqrtf(float x);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float height, float *floor, int snap);
extern Moby *ArenaReaperSpike_Spawn__FP4MobyPC4VEC3T1f(Moby *owner, const VEC3 *start, const VEC3 *end, float time);

static __inline__ float Rand01(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Rand01();
}

void FireProjectile__22ReaperBeast_FireSpikesPC4VEC3(ReaperBeast_FireSpikes *self, const VEC3 *from)
{
    Moby *moby = self->machine->moby;
    ReaperBeastParams *params = moby->params;
    VEC3 target;
    unsigned int i;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    for (i = 0; i < params->numSpikes; i++) {
        VEC3 start;
        VEC4 end;
        VEC3 offset;
        float radius;
        float half;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&start, &moby->matrix, &D_L03_002D58F0[i]);
        radius = params->spread;
        offset.z = RandRange(-radius, radius);
        half = sqrtf(radius * radius - offset.z * offset.z);
        offset.x = RandRange(-half, half);
        offset.y = 0.0f;
        end.w = 1.0f;
        end.x = target.x + offset.x;
        end.y = target.y + offset.y;
        end.z = target.z + offset.z;
        GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&end, 3.0f, 0, 1);
        ArenaReaperSpike_Spawn__FP4MobyPC4VEC3T1f(moby, &start, (const VEC3 *)&end, params->flightTime);
    }
}
