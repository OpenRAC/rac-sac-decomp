/* Skier_UpdateTripDeath__FP4Moby -- 432 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * A tripped skier slides on, a little faster than the player, and falls under
 * gravity until its animation is over; then it blows up.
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

#define FRAME_TIME (1.0f / 25.0f)

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct VehicleConfig { char data[0x50]; } VehicleConfig;

extern Moby *g_cvPMoby;
extern VehicleConfig D_L08_001F0440;
extern SoundHandle D_L08_00321C00;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *handle, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *moby);
extern void Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(Skier *vehicle, float speed, const VehicleConfig *config);
extern void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *moby, VEC3 *look, float steer, const VehicleConfig *config);
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *moby, const VehicleConfig *config, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y, float z);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

/* The larger of two values, by address. */
static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

void Skier_UpdateTripDeath__FP4Moby(Moby *moby)
{
    Skier *skier = moby->vars;
    VEC3 look;
    float minSpeed;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        moby->state = 4;
        moby->flags |= 0x20;
        MOBY_StopSound__FUi(skier->sound);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&moby->mat, 0x82A4A0ED);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &moby->mat.pos);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L08_00321C00, &moby->mat.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        return;
    }
    minSpeed = ClankVehicle_GetSpeed__FPC4Moby(g_cvPMoby) * 1.1f;
    Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(skier, *Larger(&skier->speed, &minSpeed), &D_L08_001F0440);
    Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(moby, &look, 0.0f, &D_L08_001F0440);
    if (!skier->onGround)
        skier->gravityVel -= 20.0f * FRAME_TIME * FRAME_TIME;
    skier->velocity.y += skier->gravityVel;
    Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L08_001F0440, 0);
    Orient(moby, &skier->up, &look, 0.6f);
}
