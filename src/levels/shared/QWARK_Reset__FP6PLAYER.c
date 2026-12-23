/* QWARK_Reset__FP6PLAYER -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the player as Qwark back into his starting condition: hooks up the model,
 * chooses the visible parts for the level, makes him the target of the enemies and
 * sets up the inverse kinematics of both legs.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

typedef struct IKLEG_Params {
    int joints[4];                          /* 0x00 */
    VEC3 hipAxis;                           /* 0x10 */
    VEC3 kneeAxis;                          /* 0x1C */
    VEC3 ankleAxis;                         /* 0x28 */
    float unk_34;                           /* 0x34 */
    float unk_38;                           /* 0x38 */
    float unk_3C;                           /* 0x3C */
    float unk_40;                           /* 0x40 */
    float minAngle;                         /* 0x44 */
    float maxAngle;                         /* 0x48 */
    VEC3 footAxis;                          /* 0x4C */
} IKLEG_Params;

typedef struct IKLEG_State { char pad_000[0x18C]; } IKLEG_State;

struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void *(*getJoints)(struct Moby *moby);  /* 0xB0 */
    char pad_B4[4];
    struct PLAYER *owner;                   /* 0xB8 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
    char pad_4C[0x28];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000, position at 0x030 */
    char pad_040[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float unk_274;                          /* 0x274 */
    float unk_278;                          /* 0x278 */
    char pad_27C[0x4FC];
    IKLEG_State leg[2];                     /* 0x778 */
    unsigned char adjustHeight;             /* 0xA90 */
    char pad_A91[0x1F];
    const void *unk_AB0;                    /* 0xAB0 */
    int unk_AB4;                            /* 0xAB4 */
} PLAYER;

typedef struct LevelId { int value; } LevelId;

extern LevelId G_levelId;
extern const char D_L11_002C6C08[];

extern void *QWARK_GetHeroJoints__FP4Moby(Moby *moby);
extern void GAMETARGET_SetTargetPos__FPC4VEC3(const VEC3 *pos);
extern void GAMETARGET_SetTargetMatrix__FPC7MATRIX4(const MATRIX4 *matrix);
extern void GAMETARGET_SetTargetMoby__FP4Moby(Moby *moby);
extern void VEC_SetVec3__FP4VEC3fff(VEC3 *v, float x, float y, float z);
extern void IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(IKLEG_State *state, IKLEG_Params *params);

void QWARK_Reset__FP6PLAYER(PLAYER *player)
{
    IKLEG_Params params;

    player->moby->anim->getJoints = QWARK_GetHeroJoints__FP4Moby;
    player->moby->anim->owner = player;
    if (G_levelId.value == 23) {
        player->moby->drawFlags = 0xFFF8;
    } else if (G_levelId.value == 18) {
        player->moby->drawFlags = 0xFFFF;
    } else if (G_levelId.value == 11) {
        player->moby->drawFlags = 0xFFFA;
    } else {
        player->moby->drawFlags = 0xFFFE;
    }
    player->unk_AB0 = D_L11_002C6C08;
    player->unk_AB4 = 0;
    GAMETARGET_SetTargetPos__FPC4VEC3((const VEC3 *)player->matrix.m[3]);
    GAMETARGET_SetTargetMatrix__FPC7MATRIX4(&player->matrix);
    GAMETARGET_SetTargetMoby__FP4Moby(player->moby);

    params.minAngle = -50.0f;
    params.maxAngle = -10.0f;
    params.joints[0] = 62;
    params.joints[1] = 59;
    params.joints[2] = 60;
    params.joints[3] = 61;
    params.unk_34 = 2.0f;
    params.unk_38 = 0.0f;
    params.unk_3C = 0.75f;
    params.unk_40 = -0.3f;
    VEC_SetVec3__FP4VEC3fff(&params.hipAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.kneeAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.ankleAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.footAxis, 1.0f, 0.0f, 0.0f);
    IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(&player->leg[0], &params);

    params.minAngle = -50.0f;
    params.maxAngle = -10.0f;
    params.joints[0] = 67;
    params.joints[1] = 64;
    params.joints[2] = 65;
    params.joints[3] = 66;
    params.unk_34 = 2.0f;
    params.unk_38 = 0.0f;
    params.unk_3C = 0.75f;
    params.unk_40 = -0.3f;
    VEC_SetVec3__FP4VEC3fff(&params.hipAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.kneeAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.ankleAxis, 0.0f, -1.0f, 0.0f);
    VEC_SetVec3__FP4VEC3fff(&params.footAxis, 1.0f, 0.0f, 0.0f);
    IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(&player->leg[1], &params);

    player->adjustHeight = 0;
    player->unk_278 = player->unk_274 = 35.0f;
}
