/* Skier_UpdateTrail__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Extends the snow trails of both skis while the skier touches the ground.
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

typedef struct SnowTrailConfig { int data[4]; } SnowTrailConfig;

extern const SnowTrailConfig D_L08_00224EA0[2];
extern void SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(SnowTrail *trail, const VEC3 *pos,
    const VEC3 *up, const VEC3 *look, const SnowTrailConfig *config, float alpha, int restart);

void Skier_UpdateTrail__FP4Moby(Moby *moby)
{
    Skier *skier = moby->vars;
    unsigned int i;

    if (skier->onGround) {
        for (i = 0; i < 2; i++)
            SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(&skier->trails[i], &moby->mat.pos,
                &skier->groundNormal, &moby->mat.at, &D_L08_00224EA0[i], 1.0f, 0);
    }
}
