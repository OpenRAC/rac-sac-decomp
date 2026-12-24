/* Skier_Init__FP4Moby -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a skier: constructs its content, hooks its manipulator and secondary
 * animation into the mixer, and resets its particles, snow trails and spray.
 * The retail code writes the torso rotation and clears the effects twice, once
 * in the construction and once in the setup; both writes are kept.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47;
    struct ANIM_Mixer *anim;   /* 0x48 */
    char pad_4C[8];
    void *data;             /* 0x54 */
    void *vars;             /* 0x58 */
    char pad_5C[0x1C];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

typedef struct ANIM_Mixer {
    char pad_00[0xB0];
    void (*postCallback)(Moby *moby);   /* 0xB0 */
} ANIM_Mixer;

typedef struct ANIM_Secondary { int data[6]; } ANIM_Secondary;
typedef struct ANIM_Manipulator { char pad_00[0x14]; QUAT turn; char pad_24[0x10]; } ANIM_Manipulator;
typedef struct PAR_Group { int data[10]; } PAR_Group;
typedef struct SnowTrail { int data[7]; } SnowTrail;
typedef struct SnowTrailConfig { int data[4]; } SnowTrailConfig;
typedef struct SnowSpray { int data[4]; } SnowSpray;

typedef struct SkierContent {
    char pad_00[0x90];
    const void *vtable;         /* 0x090 */
    char pad_94[0x10];
    int riderAnim;              /* 0x0A4 */
    ANIM_Secondary rider;       /* 0x0A8 */
    ANIM_Manipulator body;      /* 0x0C0 */
    QUAT torso;                 /* 0x0F4 */
    float fireAngle;            /* 0x104 */
    float pathSpeed;            /* 0x108 */
    char pad_10C[0x10];
    MATRIX4 lastMat;            /* 0x11C */
    PAR_Group particles;        /* 0x15C */
    SnowTrail trails[2];        /* 0x184 */
    SnowSpray spray;            /* 0x1BC */
    unsigned char friendlyFire; /* 0x1CC */
    unsigned char unk_1CD;      /* 0x1CD */
    unsigned char unk_1CE;      /* 0x1CE */
    void *effects;              /* 0x1D0 */
} SkierContent;

extern const int _vt$12SkierContent[];
extern const QUAT D_L08_003218E8;
extern const SnowTrailConfig D_L08_00224EA0[2];
extern void Skier_PostAnimCallback__FP4Moby(Moby *moby);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *m, unsigned bone, unsigned mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *m);
extern void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(Moby *m, ANIM_Secondary *s, unsigned bone);
extern void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(Moby *m, ANIM_Secondary *s);
extern void PAR_InitializeAsDestroyed__FP9PAR_Group(PAR_Group *g);
extern void SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(SnowTrail *trail, const SnowTrailConfig *config);
extern void SnowSpray_Reset__FP9SnowSpray(SnowSpray *spray);

static __inline__ void QuatIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

/* Constructs the content in the memory of the moby. */
static __inline__ void Construct(SkierContent *content)
{
    if (content != 0) {
        content->vtable = _vt$12SkierContent;
        QuatIdentity(&content->body.turn);
        QuatIdentity(&content->torso);
        content->effects = 0;
    }
}

int Skier_Init__FP4Moby(Moby *moby)
{
    SkierContent *v = moby->vars;
    unsigned int i;

    Construct(v);
    v->riderAnim = 20;
    moby->unk_78_16 = 2;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&v->body, 2, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(moby->anim, &v->body);
    ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(moby, &v->rider, 2);
    ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(moby, &v->rider);
    moby->anim->postCallback = Skier_PostAnimCallback__FP4Moby;
    v->torso = D_L08_003218E8;
    v->fireAngle = 0.0f;
    v->friendlyFire = 0;
    v->unk_1CD = 0;
    v->unk_1CE = 0;
    PAR_InitializeAsDestroyed__FP9PAR_Group(&v->particles);
    moby->phase = 0;
    for (i = 0; i < 2; i++)
        SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(&v->trails[i], &D_L08_00224EA0[i]);
    SnowSpray_Reset__FP9SnowSpray(&v->spray);
    v->pathSpeed = 0.0f;
    v->effects = 0;
    v->lastMat = moby->mat;
    return 1;
}
