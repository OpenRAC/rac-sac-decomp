/* EnemyJetSki_UpdatePushed__FP4Moby -- 504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Boat pushed aside by a blow: slides back on a spring and drives normally
 * again once it has come to rest and the animation is over.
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
extern float fabsf(float x);
typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad04[2]; float weight; } ANIM_Secondary;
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
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;

typedef struct BoatWeapon {
    char charge[0x28];      /* 0x00 */
    Moby *link;             /* 0x28 */
    unsigned char bigShot;  /* 0x2C */
    char pad2D[7];
    unsigned char rammed;   /* 0x34 */
    VEC3 drift;             /* 0x38 */
    BoatTrail trail;        /* 0x44 */
    BoatSpray spray;        /* 0x64 */
    VehicleEffect *effects; /* 0x68 */
    SoundCrossfader engine; /* 0x6C */
    SoundCrossfader splash; /* 0x80 */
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
    int bodyAnim;           /* 0xA0 */
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char padB8[8];
    ANIM_Manipulator body;  /* 0xC0 */
    ANIM_Manipulator gunner; /* 0xF4 */
    QUAT torso;             /* 0x128 */
    QUAT lean;              /* 0x138 */
    float fireAngle;        /* 0x148 */
    float leanAngle;        /* 0x14C */
    VEC3 lastPos;           /* 0xE8 */
    float pathSpeed;        /* 0xF4 */
    int burst;              /* 0xF8 */
    union {
        struct {
            char charge[0x28];      /* 0x00 */
            Moby *link;             /* 0x28 */
            unsigned char bigShot;  /* 0x2C */
            int pad30;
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

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
extern void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *m, VEC3 *look, float steer, const VehicleConfig *c);
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void MarkHit(VehicleHit *h, int bit) { h->flags |= bit; }

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

/* Gravity of a vehicle that is out of control. */
static __inline__ void Fall(VehicleEnemy *v)
{
    if (!v->onGround)
        v->gravityVel -= 20.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
}

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float volume);
extern SoundHandle g_l06rSoundHandle[];
extern const SoundCrossfaderConfig D_L17_001FA368;
static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }
extern const VehicleConfig D_L17_001FA2D8;

void EnemyJetSki_UpdatePushed__FP4Moby(Moby *moby)
{
    VehicleEnemy *v = moby->vars;
    VEC3 look;

    Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(moby, &look, 0.0f, &D_L17_001FA2D8);
    Fall(v);
    v->velocity.y += v->gravityVel;
    SpringTo(&v->pushPos, &v->pushVel, 0.0f, 7.0f * (1.0f / 25.0f), 0.79188955f);
    v->velocity.x += v->pushPos;
    if (fabsf(v->pushPos) < 0.5f * (1.0f / 25.0f) && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        moby->state = 0;
    MarkHit(&v->hits[0], 8);
    MarkHit(&v->hits[1], 8);
    if (Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L17_001FA2D8, 0) == 2) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, Sound(7), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->u.speedBoat.splash, moby, Sound(23), &D_L17_001FA368, 1.0f);
    }
    Orient(moby, &v->up, &look, 0.18f);
    VehicleEnemy_Moved__FP4Moby(moby);
}
