/* AmoeboidDummy_Init__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the dummy amoeboid: its scaled bone, its draw settings and the
 * animation of its mode, and in the last mode the path it follows.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MobyObject {
    char pad_00[0x118];
    unsigned int unk_118;                   /* 0x118 */
} MobyObject;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char unk_47;                   /* 0x47 */
    void *mixer;                            /* 0x48 */
    MobyObject *object;                     /* 0x4C */
    char pad_50[4];
    struct DummyParams *params;             /* 0x54 */
    struct DummyState *state;               /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
} Moby;

typedef struct DummyParams {
    char *curve;                            /* 0x00 */
} DummyParams;

typedef struct DummyState {
    char manipulator[0x24];                 /* 0x00 */
    VEC4 scale;                             /* 0x24 */
    char follow[0x10];                      /* 0x34 */
} DummyState;

extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *m, unsigned bone, unsigned mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *m);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(DummyParams *link);
extern void PathFollow_Setup__FP10PathFollowP7MATRIX4PC5Curve(char *follow, Moby *matrix, char *curve);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void SetScale(VEC4 *v, float scale)
{
    v->x = scale;
    v->y = scale;
    v->z = scale;
}

int AmoeboidDummy_Init__FP4Moby(Moby *self)
{
    DummyState *state = self->state;
    DummyParams *params = self->params;

    self->drawDistance = self->updateDistance = 60;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(state->manipulator, 0, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, state->manipulator);
    SetScale(&state->scale, 0.8f);
    self->drawFlags = 0xFFFE;
    self->object->unk_118 = 0xFFFF0001;
    if (self->mode == 0) {
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    } else if (self->mode == 1) {
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
    } else if (self->mode == 2) {
        self->unk_47 = 1;
        MOBY_InitCurveLink__FP9CurveLink(params);
        PathFollow_Setup__FP10PathFollowP7MATRIX4PC5Curve(state->follow, self, params->curve);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
    } else {
        return 0;
    }
    return 1;
}
