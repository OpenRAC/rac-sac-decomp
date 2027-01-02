/* EnemyEliteCar_UpdateAhead__FP4Moby -- 1212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives the elite car in front of the player, around or over the obstacles,
 * and drops an oil spill each time its timer runs out.
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyEliteCar_UpdatePushed__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyFuncs {
    char pad00[0x10];
    int (*damage)(struct Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source);
} MobyFuncs;

typedef struct MobyModel { char pad00[0x20]; unsigned id; char pad24[0x10]; } MobyModel;
typedef struct MobyType { int pad00; const MobyModel *models; int pad08[2]; const MobyFuncs *funcs; char pad14[0x1C]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;
    unsigned char index, state, fireState, pad47;
    char *animSet;
    char pad4C[8];
    void *data;
    void *vars;
    char pad5C[8];
    unsigned flags;
    char pad68[8];
    float timer;
} Moby;

typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;

typedef struct VehicleHit {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
} VehicleHit;

/* Something attached to a vehicle, released with it. */
struct VehicleEffect;

typedef struct EffectMethod { short offset, pad02; void (*call)(void *self, Moby *owner); } EffectMethod;
typedef struct EffectEndMethod { short offset, pad02; int (*call)(void *self, Moby *owner); } EffectEndMethod;

typedef struct VehicleEffectTable {
    EffectMethod slot0, slot1, release, slot3;
    EffectEndMethod stop;               /* tells whether the effect still ran */
} VehicleEffectTable;

typedef struct VehicleEffect {
    int pad00[2];
    const VehicleEffectTable *table;    /* 0x08 */
} VehicleEffect;

typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;

/* State shared by the enemy vehicles of the race levels. */
typedef struct VehicleEnemy {
    VEC3 up;                /* 0x00 */
    char pad0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad1F;
    float steer;            /* 0x20 */
    char pad24[8];
    float speed;            /* 0x2C */
    float friction;         /* 0x30 */
    VEC3 impulse;           /* 0x34 */
    int pad40;
    VEC3 velocity;          /* 0x44 */
    float gravityVel;       /* 0x50 */
    char pad54[0xC];
    VehicleHit hits[2];     /* 0x60 */
    const void *vtable;     /* 0x90 */
    float pushPos, pushVel; /* 0x94 */
    const Moby *obstacle;   /* 0x9C */
    ANIM_Manipulator turret; /* 0xA0 */
    QUAT torso;             /* 0xD4 */
    float fireAngle;        /* 0xE4 */
    VEC3 lastPos;           /* 0xE8 */
    float pathSpeed;        /* 0xF4 */
    int burst;              /* 0xF8 */
    union {
        struct {
            char charge[0x28];      /* 0x00 */
            Moby *link;             /* 0x28 */
            unsigned char bigShot;  /* 0x2C */
            VehicleEffect *effects; /* 0x30 */
            SoundCrossfader engine; /* 0x34 */
        } car;
        struct {
            unsigned char missile;  /* 0x00 */
            char pad01;
            unsigned char rammed;   /* 0x02 */
            VEC3 drift;             /* 0x04 */
            Moby *glow;             /* 0x10 */
            VehicleEffect *effects; /* 0x14 */
            char reticle[0x28];     /* 0x18 */
            BoatTrail trail;        /* 0x40 */
            BoatSpray spray;        /* 0x60 */
            SoundCrossfader engine; /* 0x64 */
            SoundCrossfader splash; /* 0x78 */
        } eliteBoat;
        struct {
            Moby *link;             /* 0x00 */
            unsigned char missile;  /* 0x04 */
            unsigned char rammed;   /* 0x05 */
            float yaw;              /* 0x08 */
            float yawVel;           /* 0x0C */
            char reticle[0x28];     /* 0x10 */
            VehicleEffect *effects; /* 0x38 */
            SoundCrossfader engine; /* 0x3C */
            Moby *rocket;           /* 0x50 */
        } eliteCar;
    } u;                            /* 0xFC */
} VehicleEnemy;

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

typedef struct VehicleEnemyConfig { int data[6]; } VehicleEnemyConfig;
typedef struct SoundHandle { int data[2]; } SoundHandle;

extern const VehicleConfig D_L26_00203B30;
extern const VehicleEnemyConfig D_L26_00237458;
extern const VEC3 D_L26_00237408;
extern Moby *g_cvPMoby;
extern SoundHandle g_l09rSoundHandle[];
extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *m);
extern int VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(VEC3 *goal, const Moby **hit, const VEC3 *dir, unsigned mask, VEC3 *extra);
extern void VehicleObstacle_MakeValidPos__FP4VEC3(VEC3 *pos);
extern void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *m, VEC3 *look, const VEC3 *goal, float yaw, int avoid, const VehicleEnemyConfig *c);
extern void EnemyEliteCar_Ignore__FP4Mobyb(Moby *m, int ignore);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int DamOilSpill_Create__FP4MobyPC7MATRIX4(Moby *owner, const MATRIX4 *mat);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
static __inline__ void RaiseTo(float *x, float min)
{
    if (*x < min)
        *x = min;
}

static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

void EnemyEliteCar_UpdateAhead__FP4Moby(Moby *moby)
{
    Moby *player = g_cvPMoby;
    VehicleEnemy *v = moby->vars;
    VEC3 look, goal, target, spill;
    MATRIX4 mat;
    const Moby *obstacle;
    int reaction, avoid, hit;

    SpringTo(&v->u.eliteCar.yaw, &v->u.eliteCar.yawVel, ClankVehicle_GetYaw__FPC4Moby(player), 2.0f * (1.0f / 25.0f), 0.0f);
    Vec3Copy(&goal, &moby->mat.pos);
    Vec3Copy(&target, &player->mat.pos);
    target.z += ClankVehicle_GetSpeed__FPC4Moby(player) * 16.0f;
    target.y = moby->mat.pos.y;
    reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &v->impulse, 0x17, 0);
    if (reaction == 4) {
        RaiseTo(&moby->timer, 12.0f);
        VehicleObstacle_MakeValidPos__FP4VEC3(&goal);
    }
    avoid = 1;
    if (reaction == 0) {
        Vec3Copy(&goal, &target);
        reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &v->impulse, 0x10, 0);
        if (reaction == 4)
            VehicleObstacle_MakeValidPos__FP4VEC3(&goal);
        avoid = reaction != 0;
    } else if (reaction == 1 && v->onGround && v->obstacle != obstacle) {
        avoid = 0;
        v->onGround = 0;
        v->gravityVel = 8.5f * (1.0f / 25.0f);
        v->obstacle = obstacle;
    }
    VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(moby, &look, &goal, ClankVehicle_GetYaw__FPC4Moby(g_cvPMoby), avoid, &D_L26_00237458);
    if (!v->onGround) {
        v->gravityVel -= 20.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (v->gravityVel < -25.0f * (1.0f / 25.0f))
            v->gravityVel = -25.0f * (1.0f / 25.0f);
    }
    v->velocity.y += v->gravityVel;
    EnemyEliteCar_Ignore__FP4Mobyb(moby, 1);
    hit = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L26_00203B30, 0);
    EnemyEliteCar_Ignore__FP4Mobyb(moby, 0);
    if (hit == 3) {
        moby->state = 5;
        moby->flags |= 0x20;
        return;
    }
    Orient(moby, &v->up, &look, 0.2f);
    VehicleEnemy_Moved__FP4Moby(moby);
    if (v->onGround) {
        moby->timer -= 1.0f;
        if (moby->timer <= 6.0f && moby->timer > 5.0f)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
        if (moby->timer <= 0.0f) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&spill, &moby->mat, &D_L26_00237408);
            mat = moby->mat;
            Vec3Copy(&mat.pos, &spill);
            if (DamOilSpill_Create__FP4MobyPC7MATRIX4(moby, &mat))
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(16), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.125f, 0, 1, 0.0f);
            moby->timer = 75.0f;
        }
    }
}
