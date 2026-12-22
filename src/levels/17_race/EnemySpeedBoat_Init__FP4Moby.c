/* EnemySpeedBoat_Init__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a new enemy speed boat: turret, no charge, engine sound on.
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

extern void SoundCrossfader_Init__FP15SoundCrossfader(SoundCrossfader *f);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float volume);
extern void PAR_InitializeAsDestroyed__FP9PAR_Group(void *g);
extern SoundHandle g_l06rSoundHandle[];
extern const SoundCrossfaderConfig D_L17_001FA3C8;
static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }

#define INITVEH_MID2_H
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *m, unsigned bone, unsigned mode);

extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *m);
extern void BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(void *trail, const void *config);
extern void BoatSpray_Reset__FP9BoatSpray(void *spray);
typedef struct PostAnimSet { char pad00[0xB0]; void (*postAnim)(Moby *moby); } PostAnimSet;
typedef struct MobyLayers { char pad00[0x78]; unsigned low : 16, layer : 4, high : 12; } MobyLayers;
static __inline__ void QuatReset(QUAT *q) { q->x = 0.0f; q->y = 0.0f; q->z = 0.0f; q->w = 1.0f; }
extern const char D_L17_0020E628[];
extern void EnemySpeedBoat_PostAnimCallback__FP4Moby(Moby *moby);
extern const char D_L17_0022F828[];
extern const QUAT D_L17_0032CDA0;

static __inline__ void Construct(VehicleEnemy *v)
{
    v->vtable = D_L17_0020E628;
    QuatReset(&v->turret.turn);
    QuatReset(&v->torso);
    v->u.speedBoat.effects = 0;
}

int EnemySpeedBoat_Init__FP4Moby(Moby *moby)
{
    VehicleEnemy *v = moby->vars;

    if (v)
        Construct(v);
    ((MobyLayers *)moby)->layer = 2;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&v->turret, 12, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(moby->animSet, &v->turret);
    ((PostAnimSet *)moby->animSet)->postAnim = EnemySpeedBoat_PostAnimCallback__FP4Moby;
    v->torso = D_L17_0032CDA0;
    v->fireAngle = 0.0f;
    PAR_InitializeAsDestroyed__FP9PAR_Group(v->u.speedBoat.charge);
    moby->fireState = 0;
    v->u.speedBoat.bigShot = 0;
    v->pathSpeed = 0.0f;
    v->u.speedBoat.rammed = 0;
    BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(&v->u.speedBoat.trail, D_L17_0022F828);
    BoatSpray_Reset__FP9BoatSpray(&v->u.speedBoat.spray);
    v->u.speedBoat.effects = 0;
    SoundCrossfader_Init__FP15SoundCrossfader(&v->u.speedBoat.engine);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->u.speedBoat.engine, moby, Sound(0), &D_L17_001FA3C8, 1.0f);
    SoundCrossfader_Init__FP15SoundCrossfader(&v->u.speedBoat.splash);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->u.speedBoat.splash, moby, Sound(23), &D_L17_001FA3C8, 1.0f);
    return 1;
}
