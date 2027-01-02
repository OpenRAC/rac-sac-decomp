/* EnemySpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire -- 1080 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the shooting states of the enemy speed boat: starts the aim animation and the
 * charge effect, turns the gunner towards the player, then repeats the burst
 * and returns to rest when the last shot is gone.
 * The second kind of fire and every later one set the same flag in a case of their own; the
 * retail code holds the store once, but still loads the number 2, which nothing reads.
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

typedef struct SoundHandle { int data[2]; } SoundHandle;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int b);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float a, const VEC3 *axis);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern float sqrtf(float);
extern Moby *g_cvPMoby;
extern const VEC3 G_RightVector;
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s) { out->x = a->x * s; out->y = a->y * s; out->z = a->z * s; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s) { out->x = a->x + b->x * s; out->y = a->y + b->y * s; out->z = a->z + b->z * s; }
static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static __inline__ void Vec3Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-7f)) {
        float inv = 1.0f / sqrtf(len2);

        out->x = v->x * inv;
        out->y = v->y * inv;
        out->z = v->z * inv;
    }
}

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) return lo;
    if (*hi < *v) return hi;
    return v;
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

typedef struct BoatWeapon {
    char charge[0x28];      /* 0x00 */
    Moby *link;             /* 0x28 */
    unsigned char bigShot;  /* 0x2C */
    unsigned char rammed;   /* 0x2D */
    VEC3 drift;             /* 0x30 */
    BoatTrail trail;        /* 0x3C */
    BoatSpray spray;        /* 0x5C */
    VehicleEffect *effects; /* 0x60 */
    SoundCrossfader engine; /* 0x64 */
    SoundCrossfader splash; /* 0x78 */
} BoatWeapon;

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
    int padA0;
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
        BoatWeapon speedBoat;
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

extern const VEC3 D_L17_0022F7B8;
extern int D_L17_001FA374;
extern const QUAT D_L17_0032CDA0;
extern SoundHandle g_l06rSoundHandle[];
static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(void *g, const void *cfg, int n);
extern const char D_L17_0022F7E0[];
static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = Vars(moby);

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 1)
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
    moby->fireState = 0;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->u.car.charge))
        PAR_DestroyGroup__FP9PAR_Group(v->u.car.charge);
    v->torso = D_L17_0032CDA0;
}

void EnemySpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire(Moby *moby, int fire)
{
    VehicleEnemy *v = moby->vars;

    if (fire) {
        moby->fireState = 1;
        v->burst = 3;
        switch (fire) {
        case 1:
            break;
        case 2:
            v->u.car.bigShot = 1;
            break;
        default:
            v->u.car.bigShot = 1;
            break;
        }
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
    }
    switch (moby->fireState) {
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(8), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->timer = 12.0f;
            v->fireAngle = 0.0f;
            moby->fireState = 2;
            EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(v->u.car.charge, D_L17_0022F7E0, D_L17_001FA374);
        }
        break;
    case 2: {
        VEC3 dir, target, ahead;
        float angle;

        Vec3Add(&target, &g_cvPMoby->mat.pos, &D_L17_0022F7B8);
        Vec3Sub(&dir, &target, &moby->mat.pos);
        Vec3AddScaled(&dir, &dir, &v->up, -Vec3Dot(&dir, &v->up));
        Vec3Normalize(&dir, &dir);
        Vec3Scale(&ahead, &moby->mat.at, 5.0f);
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&ahead, &dir, 1);
        if (!GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&ahead, &dir))
            angle = -angle;
        {
            float lo = -2.0944998f, hi = 2.0944998f;

            angle = *ClampRef(&angle, &lo, &hi);
        }
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&v->torso, angle, &G_RightVector);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->fireState = 3;
            moby->timer = 0.2f;
        }
        break;
    }
    case 3:
    case 4:
        moby->timer -= 1.0f / 25.0f;
        if (moby->timer <= 0.0f) {
            if (--v->burst <= 0) {
                StopFire(moby);
            } else {
                moby->fireState = 3;
                moby->timer = 0.2f;
            }
        }
        break;
    }
}
