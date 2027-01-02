/* EnemyEliteCar_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig -- 1380 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Collision answer of the enemy car. Obstacles that stop a car and hard frontal
 * impacts destroy it, other vehicles only push it back, everything else is
 * handled like for every vehicle. Returns 1 when the car was lost on an
 * obstacle that it may drive through.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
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

typedef struct SoundHandle { int data[2]; } SoundHandle;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *m, int a, int b, int c);
extern float sqrtf(float);
extern Moby *g_cvPMoby;

/* Horizontal direction of a vector that is known to be long enough. */
static __inline__ void FlatDirection(VEC2 *out, const VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->z * v->z);

    out->x = inv * v->x;
    out->y = inv * v->z;
}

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
            int pad0C;
            char reticle[0x28];     /* 0x10 */
            VehicleEffect *effects; /* 0x38 */
            SoundCrossfader engine; /* 0x3C */
            Moby *rocket;           /* 0x50 */
        } eliteCar;
    } u;                            /* 0xFC */
} VehicleEnemy;

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
extern void VehicleEnemy_RemoveFromGrid__FP4Moby(Moby *m);
extern int VehicleObstacle_GetReaction__FPC4Moby(const Moby *obstacle);

typedef struct CollSurfaceInfo {
    VEC3 normal;            /* 0x00 */
    int pad0C;
    Moby *moby;             /* 0x10 */
    int type;               /* 0x14 */
} CollSurfaceInfo;

extern void Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, float radius);
extern void Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *m, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *c);
extern const QUAT D_L26_003367A0;
static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

/* Lowers the launcher, or drops the rocket that was about to be fired. */
static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = Vars(moby);

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == 7) {
        if (v->u.eliteCar.rocket)
            MOBY_DestroyMoby__FP4MobybN21(v->u.eliteCar.rocket, 1, 1, 1);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
    }
    moby->fireState = 0;
    v->torso = D_L26_003367A0;
}

/* The car is lost: it stops firing and spins until its animation is over. */
static __inline__ void SpinOut(Moby *moby)
{
    moby->state = 4;
    StopFire(moby);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
    moby->flags |= 8;
    VehicleEnemy_RemoveFromGrid__FP4Moby(moby);
}

extern SoundHandle g_rssSoundHandle[];
extern SoundHandle g_l09rSoundHandle[];
static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

int EnemyEliteCar_ResolveCollision__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *moby, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const VehicleConfig *config)
{
    VehicleEnemy *v = Vars(moby);

    if (info->type == 2) {
        unsigned id = info->moby->type->id;

        if (id == 0xC469A500) {
            if (VehicleObstacle_GetReaction__FPC4Moby(info->moby) == 1 && !(moby->flags & 8)) {
                SpinOut(moby);
                return 1;
            }
        } else if (id == 0x8C087747 || id == 0xD12DFA65 || id == 0x474327CE) {
            if (id == 0x8C087747 && moby->fireState == 2 && !v->u.eliteCar.rammed) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(17), 1.0f, 1.0f, 1, 1.0f, 0, 0);
                g_cvPMoby->type->funcs->damage(g_cvPMoby, 2.0f, 2, 2, 0, 0, moby);
                v->u.eliteCar.rammed = 1;
            } else {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, g_rssSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
            Vehicle_DepenetrateCollision__FP4VEC3PC4VEC3T1f(out, from, info, config->radius);
            return 0;
        }
        if (!(moby->flags & 8)) {
            VEC2 at;

            FlatDirection(&at, &moby->mat.at);
            if (-(at.x * info->normal.x + at.y * info->normal.z) * v->speed >= 10.0f * 0.44704f * (1.0f / 25.0f)) {
                SpinOut(moby);
                return 0;
            }
        }
    } else if (moby->state == 1) {
        SpinOut(moby);
        return 0;
    }
    Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(moby, out, from, info, config);
    return 0;
}
