/* EnemyJetSki_Init__FP4Moby -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a new enemy jet ski: body and gunner manipulators, rider
 * animation, no charge, wake and spray reset, engine and splash sounds on.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/EnemySpeedBoat_Init__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

struct Moby;

typedef struct AnimList { char (*anims)[0x40]; } AnimList;

typedef struct AnimSet {
    char pad_00[0x88];
    char instance[0x28];        /* 0x88 */
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
    char pad_B4[0x18];
    const AnimList *list;       /* 0xCC */
} AnimSet;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char fireState;    /* 0x46 */
    AnimSet *animSet;           /* 0x48 */
    char pad_4C[0xC];
    void *vars;                 /* 0x58 */
} Moby;

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;
typedef struct ANIM_Secondary { void *instance; int pad_04[2]; float weight; } ANIM_Secondary;
typedef struct ANIM_Manipulator { char pad_00[0x14]; QUAT turn; char pad_24[0x10]; } ANIM_Manipulator;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;

typedef struct EnemyJetSkiContent {
    char pad_00[0x90];
    const void *vtable;         /* 0x90 */
    char pad_94[0xC];
    int bodyAnim;               /* 0xA0 */
    int riderAnim;              /* 0xA4 */
    ANIM_Secondary rider;       /* 0xA8 */
    char pad_B8[8];
    ANIM_Manipulator body;      /* 0xC0 */
    ANIM_Manipulator gunner;    /* 0xF4 */
    QUAT torso;                 /* 0x128 */
    QUAT lean;                  /* 0x138 */
    float fireAngle;            /* 0x148 */
    float leanAngle;            /* 0x14C */
    VEC3 lastPos;               /* 0x150 */
    float pathSpeed;            /* 0x15C */
    int burst;                  /* 0x160 */
    char charge[0x28];          /* 0x164 */
    Moby *link;                 /* 0x18C */
    unsigned char bigShot;      /* 0x190 */
    char pad_191[7];
    unsigned char rammed;       /* 0x198 */
    VEC3 drift;                 /* 0x19C */
    BoatTrail trail;            /* 0x1A8 */
    BoatSpray spray;            /* 0x1C8 */
    void *effects;              /* 0x1CC */
    SoundCrossfader engine;     /* 0x1D0 */
    SoundCrossfader splash;     /* 0x1E4 */
} EnemyJetSkiContent;

extern const char _vt$18EnemyJetSkiContent[];
extern const char D_L17_0022F788[];
extern const QUAT D_L17_0032CDA0;
extern const SoundCrossfaderConfig D_L17_001FA368;
extern SoundHandle g_l06rSoundHandle[];

extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *m, unsigned bone, unsigned mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *m);
extern void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(Moby *m, void *s, unsigned bone);
extern void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(Moby *m, void *s);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void PAR_InitializeAsDestroyed__FP9PAR_Group(void *g);
extern void BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(void *trail, const void *config);
extern void BoatSpray_Reset__FP9BoatSpray(void *spray);
extern void SoundCrossfader_Init__FP15SoundCrossfader(SoundCrossfader *f);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float volume);
extern void EnemyJetSki_PostAnimCallback__FP4Moby(Moby *moby);

static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }
static __inline__ void QuatReset(QUAT *q) { q->x = 0.0f; q->y = 0.0f; q->z = 0.0f; q->w = 1.0f; }
static __inline__ EnemyJetSkiContent *Vars(Moby *moby) { return (EnemyJetSkiContent *)moby->vars; }

static __inline__ void Construct(EnemyJetSkiContent *v)
{
    v->vtable = _vt$18EnemyJetSkiContent;
    QuatReset(&v->body.turn);
    QuatReset(&v->gunner.turn);
    QuatReset(&v->torso);
    QuatReset(&v->lean);
    v->effects = 0;
}

static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    Vars(moby)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

/* Starts an animation of the rider on top of the one of the jet ski; it
 * snaps when the rider had none, and blends over the given time otherwise. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float blend, float weight)
{
    EnemyJetSkiContent *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(&moby->animSet->list->anims[anim], moby->animSet->instance);
    if (v->riderAnim == 8)
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    else
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, blend, 0.0f);
    v->riderAnim = anim;
    v->rider.weight = weight;
}

int EnemyJetSki_Init__FP4Moby(Moby *moby)
{
    EnemyJetSkiContent *v = moby->vars;

    if (v)
        Construct(v);
    v->riderAnim = 8;
    v->effects = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&v->body, 5, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(moby->animSet, &v->body);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&v->gunner, 6, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(moby->animSet, &v->gunner);
    ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(moby, &v->rider, 2);
    ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(moby, &v->rider);
    moby->animSet->postAnim = EnemyJetSki_PostAnimCallback__FP4Moby;
    v->torso = D_L17_0032CDA0;
    v->fireAngle = 0.0f;
    v->lean = D_L17_0032CDA0;
    v->leanAngle = 0.0f;
    PAR_InitializeAsDestroyed__FP9PAR_Group(v->charge);
    moby->fireState = 5;
    v->bigShot = 0;
    v->pathSpeed = 0.0f;
    v->rammed = 0;
    BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(&v->trail, D_L17_0022F788);
    BoatSpray_Reset__FP9BoatSpray(&v->spray);
    SetBodyAnim(moby, 0);
    SetRiderAnim(moby, 6, 0.0f, 1.0f);
    SoundCrossfader_Init__FP15SoundCrossfader(&v->engine);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->engine, moby, Sound(4), &D_L17_001FA368, 1.0f);
    SoundCrossfader_Init__FP15SoundCrossfader(&v->splash);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&v->splash, moby, Sound(23), &D_L17_001FA368, 1.0f);
    return 1;
}
