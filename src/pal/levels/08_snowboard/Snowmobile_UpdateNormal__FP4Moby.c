/* Snowmobile_UpdateNormal__FP4Moby -- 1252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Normal driving of a snowmobile: heads for a point ahead of the player around the
 * obstacles, falls, reacts to collisions, drops its mines from time to time and
 * updates the snow trails and the engine sound.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX4 {
    VEC3 left; float pad_0C;
    VEC3 up; float pad_1C;
    VEC3 at; float pad_2C;
    VEC3 pos; float pad_3C;
} MATRIX4;

typedef struct SnowTrail { char pad_00[0x1C]; } SnowTrail;
typedef struct SnowTrailConfig { char pad_00[0x10]; } SnowTrailConfig;
typedef struct SoundCrossfader { char pad_00[0x14]; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { char pad_00[0x10]; } SoundCrossfaderConfig;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct VehicleConfig { char pad_00[0x50]; } VehicleConfig;
typedef struct VehicleEnemyConfig { char pad_00[0x18]; } VehicleEnemyConfig;

typedef struct Snowmobile {
    VEC3 up;                        /* 0x000 */
    VEC3 groundUp;                  /* 0x00C */
    char pad_018[6];
    unsigned char onGround;         /* 0x01E */
    char pad_01F[0xD];
    float speed;                    /* 0x02C */
    char pad_030[4];
    VEC3 direction;                 /* 0x034 */
    int pad_040;
    VEC3 velocity;                  /* 0x044 */
    float gravityVel;               /* 0x050 */
    char pad_054[0x3C];
    float yaw;                      /* 0x090 */
    float yawVel;                   /* 0x094 */
    SnowTrail trails[3];            /* 0x098 */
    float spray[2];                 /* 0x0EC */
    int soundDelay;                 /* 0x0F4 */
    VEC3 lastPos;                   /* 0x0F8 */
    SoundCrossfader engineSound;    /* 0x104 */
    unsigned char wasOnGround;      /* 0x118 */
} Snowmobile;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    Snowmobile *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *g_cvPMoby;
extern const VehicleEnemyConfig D_L08_00224F90;
extern const VehicleConfig D_L08_001F0598;
extern const VEC3 D_L08_00224F68[3];
extern const SnowTrailConfig D_L08_00224FA8[3];
extern const SoundHandle g_smSoundHandle;
extern const SoundCrossfaderConfig D_L08_001F0698;

extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *m);
extern int VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(VEC3 *goal, const Moby **hit, const VEC3 *dir, unsigned int mask, VEC3 *extra);
extern void VehicleObstacle_AvoidMustGoObstacle__FPC4MobyP4VEC3(const Moby *obstacle, VEC3 *pos);
extern void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *m, VEC3 *look, const VEC3 *goal, float yaw, int avoid, const VehicleEnemyConfig *c);
extern void Snowmobile_Ignore__FP4Mobyb(Moby *m, int ignore);
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void SnowmobileMine_Create__FP4MobyPC4VEC3(Moby *owner, const VEC3 *pos);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern float VehicleEnemy_GetPauseTimeModifier__Fv(void);
extern void SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(SnowTrail *trail, const VEC3 *pos, const VEC3 *up, const VEC3 *look, const SnowTrailConfig *config, float alpha, int restart);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float speed);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *f, const SoundCrossfaderConfig *c, float speed);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in) { out->x = in->x; out->y = in->y; out->z = in->z; }
static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) return lo;
    if (*hi < *v) return hi;
    return v;
}

/* Critically damped spring; step is the frequency times the frame time and
 * decay is exp(-step). */
static __inline__ void Spring(float *pos, float *vel, float goal, float step, float decay)
{
    float d = *pos - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    *pos = n + goal;
}

/* Points the model along the vehicle. */
static __inline__ void Orient(Moby *self, const VEC3 *up, const VEC3 *look)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&self->matrix.left, &self->matrix.at, up, look);
    CopyVector(&self->matrix.up, up);
}

void Snowmobile_UpdateNormal__FP4Moby(Moby *self)
{
    Snowmobile *state = self->state;
    Moby *player = g_cvPMoby;
    VEC3 look;
    VEC3 goal;
    VEC3 ahead;
    VEC3 extra;
    const Moby *obstacle;
    int avoid = 1;
    int reaction;

    Spring(&state->yaw, &state->yawVel, ClankVehicle_GetYaw__FPC4Moby(player), 3.0f * (1.0f / 25.0f), 0.0f);
    CopyVector(&goal, &self->matrix.pos);
    CopyVector(&ahead, &player->matrix.pos);
    ahead.z += ClankVehicle_GetSpeed__FPC4Moby(player) * 25.0f;
    ahead.y = self->matrix.pos.y;
    reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &state->direction, 0x14, &extra);
    if (reaction == 0) {
        CopyVector(&goal, &ahead);
        reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &state->direction, 0x10, &extra);
        avoid = reaction != 0;
    }
    if (reaction == 4) {
        {
            VEC3 before = extra;
            VEC3 change;

            VehicleObstacle_AvoidMustGoObstacle__FPC4MobyP4VEC3(obstacle, &extra);
            Subtract(&change, &extra, &before);
            Add(&goal, &goal, &change);
        }
    }
    VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(self, &look, &goal, state->yaw, avoid, &D_L08_00224F90);
    if (!state->onGround) {
        state->gravityVel -= 25.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (state->gravityVel < -25.0f * (1.0f / 25.0f))
            state->gravityVel = -25.0f * (1.0f / 25.0f);
    }
    state->velocity.y += state->gravityVel;
    Snowmobile_Ignore__FP4Mobyb(self, 1);
    if (Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(self, &D_L08_001F0598, 0) == 3) {
        self->mode = 2;
        self->flags |= 0x20;
        return;
    }
    Orient(self, &state->up, &look);
    VehicleEnemy_Moved__FP4Moby(self);
    if (state->onGround) {
        unsigned int i;

        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            for (i = 0; i < 3; i++) {
                VEC3 pos;

                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L08_00224F68[i]);
                SnowmobileMine_Create__FP4MobyPC4VEC3(self, &pos);
            }
            self->timer += MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 62.0f * VehicleEnemy_GetPauseTimeModifier__Fv();
        }
        for (i = 0; i < 3; i++) {
            SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(&state->trails[i], &self->matrix.pos, &state->groundUp, &self->matrix.at,
                &D_L08_00224FA8[i], 1.0f, state->wasOnGround ^ 1);
        }
    }
    state->wasOnGround = state->onGround;
    CopyVector(&state->lastPos, &self->matrix.pos);
    {
        float volume = (state->speed - 28.0f * 0.44704f * (1.0f / 25.0f)) / (24.0f * 0.44704f * (1.0f / 25.0f));
        float lo = 0.0f, hi = 1.0f;

        volume = *ClampRef(&volume, &lo, &hi);
        if (state->soundDelay > 0) {
            if (--state->soundDelay <= 0)
                SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&state->engineSound, self, &g_smSoundHandle, &D_L08_001F0698, volume);
        } else {
            SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&state->engineSound, &D_L08_001F0698, volume);
        }
    }
}
