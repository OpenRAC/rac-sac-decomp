/* TitaniumBolt_Init__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a titanium bolt: drops it if it was already found, else starts its
 * two attention flares and finds the point on the floor below it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct TieLink {
    unsigned int id;
} TieLink;

typedef struct AttentionGetter {
    char pad_00[0x1C];
} AttentionGetter;

typedef struct TitaniumBoltParams {
    char pad_00[0x14];
    int level;                  /* 0x14 */
    TieLink tie;                /* 0x18 */
    unsigned char bolt;         /* 0x1C */
} TitaniumBoltParams;

typedef struct TitaniumBoltState {
    AttentionGetter flares[2];  /* 0x00 */
    int level;                  /* 0x38 */
    VEC3 floorPos;              /* 0x3C */
} TitaniumBoltState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    TitaniumBoltParams *params; /* 0x54 */
    TitaniumBoltState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance; /* 0x77 */
} Moby;

extern int G_levelId;
extern const VEC3 D_L01_002AE560;
extern const float D_L01_002AE570[];
extern const float D_L01_002AE580[];
extern const float D_L01_002AE588[];
extern const float D_L01_002AE590[];

extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern int GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(unsigned int level, unsigned int bolt);
extern void AttentionGetter_Reset__FP15AttentionGetterffff(AttentionGetter *self, float a, float b, float c, float d);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);

int TitaniumBolt_Init__FP4Moby(Moby *moby)
{
    TitaniumBoltParams *params = moby->params;
    TitaniumBoltState *state = moby->state;
    int i;

    MOBY_InitTieLink__FP7TieLink(&params->tie);
    state->level = params->level ? params->level : G_levelId;
    if (GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(state->level, params->bolt))
        return -1;
    moby->flags |= 0x4000;
    moby->drawDistance = 60;
    moby->updateDistance = 60;
    for (i = 0; i < 2; i++)
        AttentionGetter_Reset__FP15AttentionGetterffff(&state->flares[i], D_L01_002AE570[i], D_L01_002AE580[i],
            D_L01_002AE588[i], D_L01_002AE590[i]);
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(moby, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->floorPos, &moby->matrix, &D_L01_002AE560);
    GU_ClampToFloor__FP4VEC3fPfb(&state->floorPos, 1.0f, 0, 1);
    return 1;
}
