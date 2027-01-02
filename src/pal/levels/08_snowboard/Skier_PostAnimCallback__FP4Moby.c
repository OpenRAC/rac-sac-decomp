/* Skier_PostAnimCallback__FP4Moby -- 1524 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Once the pose of a skier is known, places the charge effect at the muzzle of
 * its gun, fires the laser at the right moment of the shooting animation, and
 * updates the attached effects.
 * For the laser the direction of the gun is worked out twice, once for the shot and
 * once to move the muzzle forward, as in the retail code.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct ANIM_BlendInfo { int data[4]; } ANIM_BlendInfo;
typedef struct ANIM_Instance { char pad_00[0x10]; ANIM_BlendInfo blend; } ANIM_Instance;
typedef struct ANIM_Secondary { ANIM_Instance *instance; int pad_04[2]; float rate; } ANIM_Secondary;

/* The animation played by a moby. */
typedef struct AnimSet {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} AnimSet;

typedef struct Moby {
    MATRIX4 mat;                /* 0x00 */
    const void *type;           /* 0x40 */
    unsigned char index;        /* 0x44 */
    unsigned char state;        /* 0x45 */
    unsigned char fireState;    /* 0x46 */
    char pad_47;
    AnimSet *animSet;           /* 0x48 */
    char pad_4C[0xC];
    void *vars;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

/* Something attached to a vehicle, released with it. */
typedef struct EffectMethod { short offset, pad_02; void (*call)(void *self, Moby *owner); } EffectMethod;
typedef struct EffectEndMethod { short offset, pad_02; int (*call)(void *self, Moby *owner); } EffectEndMethod;

typedef struct VehicleEffectTable {
    EffectMethod slot0, slot1, release, slot3;
    EffectEndMethod stop;
} VehicleEffectTable;

typedef struct VehicleEffect {
    int pad_00[2];
    const VehicleEffectTable *table; /* 0x08 */
} VehicleEffect;

typedef struct EffectCallbackManager { VehicleEffect *first; } EffectCallbackManager;
typedef struct EnergyChargeGroup { char data[0x28]; } EnergyChargeGroup;
typedef struct SnowTrail { char data[0x1C]; } SnowTrail;

/* State of an enemy skier. */
typedef struct Skier {
    VEC3 up;                    /* 0x00 */
    VEC3 groundNormal;          /* 0x0C */
    char pad_18[6];
    unsigned char onGround;     /* 0x1E */
    char pad_1F[0xD];
    float speed;                /* 0x2C */
    float friction;             /* 0x30 */
    char pad_34[0x10];
    VEC3 velocity;              /* 0x44 */
    float gravityVel;           /* 0x50 */
    char pad_54[0x40];
    float pushPos;              /* 0x94 */
    float pushVel;              /* 0x98 */
    const Moby *obstacle;       /* 0x9C */
    int bodyAnim;               /* 0xA0 */
    int riderAnim;              /* 0xA4 */
    ANIM_Secondary rider;       /* 0xA8 */
    char pad_B8[0x3C];
    QUAT torso;                 /* 0xF4 */
    char pad_104[8];
    int burst;                  /* 0x10C: shots left */
    char pad_110[0x4C];
    EnergyChargeGroup charge;   /* 0x15C */
    SnowTrail trails[2];        /* 0x184 */
    char pad_1BC[8];
    unsigned int sound;         /* 0x1C4 */
    char pad_1C8[8];
    EffectCallbackManager effects; /* 0x1D0 */
} Skier;

typedef struct EnergyEmitterConfig { float data[6]; } EnergyEmitterConfig;

/* Moment of the shooting animation at which the laser leaves the gun. */
#define SHOT_TIME (4.1f / 30.0f)

extern const VEC3 D_L08_00224E68;
extern const EnergyEmitterConfig D_L08_00224F20;
extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const EnergyEmitterConfig *config, float charge, const VEC3 *pos);
extern float ANIM_SecondaryPlayTime__FP4Moby(Moby *moby);
extern Moby *Skier_AdjustDirToHitTarget__FP4MobyP4VEC3T1(Moby *moby, VEC3 *pos, VEC3 *dir);
extern void SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(const VEC3 *pos, const VEC3 *dir, Moby *owner, Moby *target);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *a, float s) { out->x = a->x * s; out->y = a->y * s; out->z = a->z * s; }

/* Unit vector along v, or the given direction when v is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *otherwise)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 9.5367431640625e-7f) {
        Vec3Copy(out, otherwise);
    } else {
        float inv = 1.0f / sqrtf(len2);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

/* Position of the muzzle of the gun and, when asked for, its direction. */
static __inline__ void GetMuzzle(Moby *moby, VEC3 *pos, VEC3 *dir)
{
    MATRIX4 hand;
    VEC3 offset;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &hand, 28, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &hand, &D_L08_00224E68);
    if (dir)
        NormalizeOr(dir, &hand.left, &moby->mat.at);
    NormalizeOr(&offset, &hand.left, &moby->mat.at);
    Vec3Scale(&offset, &offset, 0.25f);
    Vec3Add(pos, pos, &offset);
    pos->z += 0.3f;
}

/* Moves the charge effect to the muzzle of the gun. */
#define UPDATE_CHARGE(moby, skier, amount) ({ \
    VEC3 pos; \
    GetMuzzle(moby, &pos, 0); \
    EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&(skier)->charge, &D_L08_00224F20, amount, &pos); \
})

/* Fires the laser from the muzzle of the gun, turned towards what it can hit. */
#define SHOOT_LASER(moby) ({ \
    VEC3 pos; \
    VEC3 dir; \
    GetMuzzle(moby, &pos, &dir); \
    SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(&pos, &dir, moby, Skier_AdjustDirToHitTarget__FP4MobyP4VEC3T1(moby, &pos, &dir)); \
})

void Skier_PostAnimCallback__FP4Moby(Moby *moby)
{
    Skier *skier = moby->vars;

    if (moby->fireState == 2) {
        UPDATE_CHARGE(moby, skier, moby->timer / 12.0f);
    } else if (moby->fireState == 3) {
        float time = ANIM_SecondaryPlayTime__FP4Moby(moby);

        if (time <= SHOT_TIME) {
            if (time + skier->rider.rate * (1.0f / 25.0f) > SHOT_TIME) {
                SHOOT_LASER(moby);
                if (skier->burst == 3)
                    PAR_DestroyGroup__FP9PAR_Group(&skier->charge);
                moby->fireState = 4;
            } else if (skier->burst == 3) {
                UPDATE_CHARGE(moby, skier, 1.0f);
            }
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&skier->effects, moby);
}
