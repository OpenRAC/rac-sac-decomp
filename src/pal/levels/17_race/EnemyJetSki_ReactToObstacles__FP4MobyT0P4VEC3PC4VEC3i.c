/* EnemyJetSki_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i -- 500 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chooses the goal of the frame. An obstacle in the way either moves the goal,
 * makes the boat jump, or puts the formation in single file. Returns whether
 * the goal was changed to avoid something.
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

extern Moby *g_cvPMoby;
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

typedef struct Formation {
    char pad00[0xD];
    unsigned char singleFile;
} Formation;

extern const VEC3 *ClankVehicle_GetVelocity__FPC4Moby(const Moby *m);
extern void VehicleFormation_SetSingleFile__FP4Moby(Moby *f);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
extern int VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(VEC3 *goal, const Moby **hit, const VEC3 *dir, unsigned mask, VEC3 *extra);
extern int VehicleObstacle_InPlayerReaction__FPC4MobyPC4VEC3T1(const Moby *obstacle, const VEC3 *pos, const VEC3 *vel);
extern int VehicleObstacle_GetJumpReaction__FPC4Moby(const Moby *obstacle);
static __inline__ int Avoids(int reaction) { return reaction != 0 && reaction != 4; }

int EnemyJetSki_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(Moby *moby, Moby *formation, VEC3 *goal, const VEC3 *target, int single)
{
    VehicleEnemy *v = moby->vars;
    Moby *player = g_cvPMoby;
    const Moby *obstacle;
    int avoid = 1;
    int reaction, jump, free;

    Vec3Copy(goal, &moby->mat.pos);
    reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(goal, &obstacle, &v->impulse, 0x17, 0);
    if (reaction == 2) {
        const VEC3 *velocity = ClankVehicle_GetVelocity__FPC4Moby(player);

        if (VehicleObstacle_InPlayerReaction__FPC4MobyPC4VEC3T1(obstacle, &player->mat.pos, velocity)) {
            avoid = 0;
            Vec3Copy(goal, target);
        }
    } else if (reaction == 1 && v->onGround && v->obstacle != obstacle) {
        avoid = 0;
        Vec3Copy(goal, target);
        jump = VehicleObstacle_GetJumpReaction__FPC4Moby(obstacle);
        free = !((Formation *)formation->data)->singleFile || !single;
        if (jump == 1) {
            v->onGround = 0;
            v->gravityVel = 6.5f * (1.0f / 25.0f);
            v->obstacle = obstacle;
        } else if (jump == 2 && free) {
            v->obstacle = obstacle;
        }
    } else {
        if (reaction == 4)
            VehicleFormation_SetSingleFile__FP4Moby(formation);
        Vec3Copy(goal, target);
        reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(goal, &obstacle, &v->impulse, 0x10, 0);
        avoid = Avoids(reaction);
        if (reaction == 4)
            VehicleFormation_SetSingleFile__FP4Moby(formation);
    }
    return avoid;
}
