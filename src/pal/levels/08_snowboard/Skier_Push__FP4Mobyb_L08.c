/* Skier_Push__FP4Mobyb -- 232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pushes a skier to one side: the matching animation starts at half speed and
 * the sideways drift is set.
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

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ Skier *Vars(Moby *moby) { return (Skier *)moby->vars; }

static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    Vars(moby)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

void Skier_Push__FP4Mobyb(Moby *moby, int right)
{
    if (moby->state != 3 && !(moby->flags & 8)) {
        Skier *skier;

        moby->state = 3;
        skier = Vars(moby);
        if (right) {
            SetBodyAnim(moby, 4);
            skier->pushPos = 15.0f * (1.0f / 25.0f);
        } else {
            SetBodyAnim(moby, 3);
            skier->pushPos = -15.0f * (1.0f / 25.0f);
        }
        moby->animSet->speed = 0.5f;
        skier->pushVel = 0.0f;
        skier->friction = 0.0f;
    }
}
