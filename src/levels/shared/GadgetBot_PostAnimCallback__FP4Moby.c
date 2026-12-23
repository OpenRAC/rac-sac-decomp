/* GadgetBot_PostAnimCallback__FP4Moby -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the robot's state callbacks after its animation, splashes its feet, draws
 * the glow of its three lights and places its helmet, electricity and effects.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct Moby;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct GadgetBotData {
    char pad_00[0x20];
    EffectCallbackManager effects;  /* 0x20 */
    StateMachine states;            /* 0x24 */
    StateMachine playerStates;      /* 0x38 */
    char pad_4C[0x194];
    VEC3 lights[3];                 /* 0x1E0 */
    int colorIndex;                 /* 0x204 */
    char pad_208[0x14];
    unsigned int flags;             /* 0x21C */
    struct Moby *helm;              /* 0x220 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotData *state;           /* 0x58 */
} Moby;

extern Moby *D_L04_00289A14;
extern const unsigned int D_L04_002CCC10[];
extern const unsigned int D_L04_002CCC20[];
extern int D_L04_0034618C;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *moby);
extern void GadgetBot_FootSplash__FP4MobyUi(Moby *self, unsigned int bone);
extern void GadgetBot_UpdateElectricity__FP4Moby(Moby *self);
extern void GadgetBotHelm_SetHeadMat__FP4MobyPC7MATRIX4(Moby *helm, const MATRIX4 *head);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
                                                            unsigned int bone, int scaled,
                                                            int interpolated);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w,
                                               float h, unsigned int color, int unused, float angle);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GadgetBot_PostAnimCallback__FP4Moby(Moby *self)
{
    GadgetBotData *data = self->state;
    unsigned int color;
    unsigned int material;
    unsigned int i;

    if (self == D_L04_00289A14) {
        color = 0xFFFFFFFF;
        PostAnimCallback__12StateMachineP4Moby(&data->playerStates, self);
    } else {
        color = D_L04_002CCC20[data->colorIndex];
        PostAnimCallback__12StateMachineP4Moby(&data->states, self);
    }

    if (data->flags & 1) {
        if (data->flags & 2)
            GadgetBot_FootSplash__FP4MobyUi(self, 0x16);
        if (data->flags & 4)
            GadgetBot_FootSplash__FP4MobyUi(self, 0x1A);
    }

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L04_0034618C, 0, 0, 1, 1, 0, 3, 0, 0);
    for (i = 0; i < 3; i++) {
        MATRIX4 bone;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &bone, D_L04_002CCC10[i], 1, 0);
        CopyVec(&data->lights[i], (VEC3 *)&bone.row[3]);
        DRAW_Draw2DCard__FPC4VEC3UiffUiif((VEC3 *)&bone.row[3], material, 0.1f, 0.1f, color, 0,
                                          0.0f);
    }

    if (data->helm != 0) {
        MATRIX4 head;
        VEC3 side;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &head, 6, 1, 0);
        CopyVec(&side, (VEC3 *)&head.row[0]);
        CopyVec((VEC3 *)&head.row[0], (VEC3 *)&head.row[1]);
        CopyVec((VEC3 *)&head.row[1], (VEC3 *)&head.row[2]);
        CopyVec((VEC3 *)&head.row[2], &side);
        GadgetBotHelm_SetHeadMat__FP4MobyPC7MATRIX4(data->helm, &head);
    }
    GadgetBot_UpdateElectricity__FP4Moby(self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&data->effects, self);
}
