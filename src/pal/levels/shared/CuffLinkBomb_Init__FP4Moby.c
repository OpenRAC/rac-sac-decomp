/* CuffLinkBomb_Init__FP4Moby -- 452 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Constructs the state of a new bomb: its content object, ribbon trail, random
 * spin and mover, and shows the mesh that fits the gadget.
 */

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct Moby Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} MobyAnim;

struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;             /* 0x48 */
    char pad_4C[0xC];
    void *state;                /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
};

typedef struct RIBBON_Linear2DSettings {
    char pad_00[0x28];
} RIBBON_Linear2DSettings;

typedef struct RIBBON_Linear2DFlatGroup {
    char pad_00[0x18];
} RIBBON_Linear2DFlatGroup;

typedef struct MoverMoby {
    char pad_00[0x70];
    Moby *ground;               /* 0x70 */
    char pad_74[0x18];
} MoverMoby;

typedef struct CuffLinkBombState {
    int unk_00;                 /* 0x000 */
    int unk_04;                 /* 0x004 */
    const void *vtbl;           /* 0x008 */
    Moby *moby;                 /* 0x00C */
    char pad_10[0x2C];
    RIBBON_Linear2DFlatGroup ribbons;   /* 0x03C */
    char pad_54[4];
    QUAT targetRotation;        /* 0x058 */
    QUAT rotation;              /* 0x068 */
    char pad_78[4];
    float angle;                /* 0x07C */
    char pad_80[4];
    int blinkTimer;             /* 0x084 */
    unsigned char delayed;      /* 0x088 */
    char pad_89[7];
    float age;                  /* 0x090 */
    float pulse;                /* 0x094 */
    float unk_98;               /* 0x098 */
    MoverMoby mover;            /* 0x09C */
    char pad_128[0x68];
    unsigned char unk_190;      /* 0x190 */
} CuffLinkBombState;

typedef struct GadgetData {
    char pad_00[0x5C];
    int skin;                   /* 0x5C */
} GadgetData;

extern const char _vt$19CuffLinkBombContent[];
extern int D_L01_0026B694;
extern const RIBBON_Linear2DSettings D_L01_002AB998[];
extern const char G_moverMoby_defaultStaticMoverConfig[];

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void RIBBON_CreateLinear2DFlatRibbonGroup__FP24RIBBON_Linear2DFlatGroupiPC23RIBBON_Linear2DSettings(RIBBON_Linear2DFlatGroup *group, int count, const RIBBON_Linear2DSettings *settings);
extern int rand(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void CuffLinkBomb_PostAnimCallback__FP4Moby(Moby *moby);
extern void MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(Moby *moby, MoverMoby *mover, const void *config);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);

static __inline__ void Quat_SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ CuffLinkBombState *Construct(CuffLinkBombState *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtbl = _vt$19CuffLinkBombContent;
        Quat_SetIdentity(&self->targetRotation);
        Quat_SetIdentity(&self->rotation);
    }
    return self;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * (1.0f / 2147483648.0f) * range + low;
}

int CuffLinkBomb_Init__FP4Moby(Moby *self)
{
    CuffLinkBombState *state = Construct(self->state);
    int skin = GADGET_GetData__FUi(12)->skin;

    RIBBON_CreateLinear2DFlatRibbonGroup__FP24RIBBON_Linear2DFlatGroupiPC23RIBBON_Linear2DSettings(
        &state->ribbons, D_L01_0026B694, &D_L01_002AB998[skin]);
    state->angle = RandomRange(-3.14159265f, 3.14159265f);
    MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
    self->flags |= 0x800;
    state->blinkTimer = 12;
    state->moby = self;
    state->delayed = 0;
    state->unk_190 = 0;
    self->anim->postAnim = CuffLinkBomb_PostAnimCallback__FP4Moby;
    state->age = 0.0f;
    state->unk_98 = 0.0f;
    state->pulse = -1.0f;
    state->mover.ground = 0;
    MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(self, &state->mover, G_moverMoby_defaultStaticMoverConfig);
    if (GADGET_IsTransformed__FUi(12)) {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 0, 0);
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 1);
    } else {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 0, 1);
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 0);
    }
    return 1;
}
