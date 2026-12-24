/* EnemyEliteCar_Init__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a new enemy elite car: turret, missile reticle and engine sound.
 * The effects pointer is cleared twice, as in the original code: by the
 * constructor and again right after it.
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyCycle_Init__FP4Moby.c.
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

typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;

/* State of the enemy elite car. */
typedef struct VehicleEnemy {
    char pad00[0x90];
    const void *vtable;     /* 0x90 */
    char pad94[0xC];
    ANIM_Manipulator turret; /* 0xA0 */
    QUAT torso;             /* 0xD4 */
    float fireAngle;        /* 0xE4 */
    VEC3 lastPos;           /* 0xE8 */
    float pathSpeed;        /* 0xF4 */
    int burst;              /* 0xF8 */
    Moby *link;             /* 0xFC */
    unsigned char missile;  /* 0x100 */
    unsigned char rammed;   /* 0x101 */
    float yaw;              /* 0x104 */
    int field_108;          /* 0x108 */
    char reticle[0x28];     /* 0x10C */
    void *effects;          /* 0x134 */
    SoundCrossfader engine; /* 0x138 */
    Moby *rocket;           /* 0x14C */
} VehicleEnemy;

typedef struct PostAnimSet { char pad00[0xB0]; void (*postAnim)(Moby *moby); } PostAnimSet;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;

extern const char _vt$20EnemyEliteCarContent[];
extern const QUAT D_L26_003367A0;
extern const char D_L26_00237470[];
extern const SoundCrossfaderConfig D_L26_00203B80;
extern SoundHandle g_l09rSoundHandle[];
typedef struct MobyRef { Moby *moby; } MobyRef;
extern MobyRef g_cvPMoby;
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *m, unsigned bone, unsigned mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *m);
extern void EnemyEliteCar_PostAnimCallback__FP4Moby(Moby *moby);
extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned a, unsigned b, const void *params);
extern void SoundCrossfader_Init__FP15SoundCrossfader(SoundCrossfader *f);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float volume);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void QuatReset(QUAT *q) { q->x = 0.0f; q->y = 0.0f; q->z = 0.0f; q->w = 1.0f; }
static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

static __inline__ void Construct(VehicleEnemy *v)
{
    v->vtable = _vt$20EnemyEliteCarContent;
    QuatReset(&v->turret.turn);
    QuatReset(&v->torso);
    v->effects = 0;
}

int EnemyEliteCar_Init__FP4Moby(Moby *moby)
{
    VehicleEnemy *v = moby->vars;

    if (v)
        Construct(v);
    v->effects = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&v->turret, 5, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(moby->animSet, &v->turret);
    ((PostAnimSet *)moby->animSet)->postAnim = EnemyEliteCar_PostAnimCallback__FP4Moby;
    v->torso = D_L26_003367A0;
    v->fireAngle = 0.0f;
    moby->fireState = 0;
    v->missile = 0;
    v->pathSpeed = 0.0f;
    Vec3Copy(&v->lastPos, &moby->mat.pos);
    v->burst = 0;
    v->yaw = ClankVehicle_GetYaw__FPC4Moby(g_cvPMoby.moby);
    v->field_108 = 0;
    v->rocket = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(v->reticle, 7, 0x106, 0, D_L26_00237470);
    SoundCrossfader_Init__FP15SoundCrossfader(&v->engine);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->engine, moby, Sound(2), &D_L26_00203B80, 1.0f);
    return 1;
}
