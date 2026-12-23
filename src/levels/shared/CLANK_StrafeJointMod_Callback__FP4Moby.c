/* CLANK_StrafeJointMod_Callback__FP4Moby -- 1112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adjusts Clank's joints after animation: turns the head, bends the body while strafing and, during
 * the watched animation, moves the turn of the root bone into the matrix of the player.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC4 left, up, at; } MATRIX3;
typedef struct MATRIX4 {
    VEC3 left; float leftW;
    VEC3 up; float upW;
    VEC3 at; float atW;
    VEC3 pos; float posW;
} MATRIX4;

typedef struct State { char pad_00[0x4]; } State;
typedef struct StateMachine { int unk_00; State *state; } StateMachine;

struct CLANK;

typedef struct MobySub {
    char pad_00[0xB8];
    struct CLANK *clank;            /* 0xB8 */
} MobySub;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x8];
    MobySub *sub;                   /* 0x48 */
} Moby;

typedef struct BoneComponent {
    char pad_00[0x20];
    QUAT rot;                       /* 0x20 */
} BoneComponent;

typedef struct AnimTranslator { int unk_00; } AnimTranslator;

typedef struct CLANK {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    unsigned int abilities;         /* 0x264 */
    char pad_268[0xDC];
    int moveState;                  /* 0x344 */
    char pad_348[0x6C];
    int strafing;                   /* 0x3B4 */
    char pad_3B8[0x4];
    int gadgetMode;                 /* 0x3BC */
    char pad_3C0[0x6F4];
    StateMachine states;            /* 0xAB4 */
    char pad_ABC[0xC];
    State stateAC8;                 /* 0xAC8 */
    char pad_ACC[0xC];
    State stateAD8;                 /* 0xAD8 */
    char pad_ADC[0x18];
    State stateAF4;                 /* 0xAF4 */
    char pad_AF8[0xA0];
    State stateB98;                 /* 0xB98 */
    char pad_B9C[0x5C];
    State stateBF8;                 /* 0xBF8 */
    char pad_BFC[0x14];
    State stateC10;                 /* 0xC10 */
    char pad_C14[0x114];
    State stateD28;                 /* 0xD28 */
    char pad_D2C[0x14];
    StateMachine weaponStates;      /* 0xD40 */
    char pad_D48[0xC];
    State stateD54;                 /* 0xD54 */
    char pad_D58[0x230];
    MATRIX4 startMatrix;            /* 0xF88 */
    VEC3 startDir;                  /* 0xFC8 */
    unsigned char turnPhase;        /* 0xFD4 */
    int turnAnim;                   /* 0xFD8 */
    char pad_FDC[0x178];
    AnimTranslator translator;      /* 0x1154 */
} CLANK;

extern const VEC3 G_AtVector;
extern CLANK *g_pActivePlayer;

extern void AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(AnimTranslator *translator, Moby *moby);
extern void CLANK_UpdateHeadTurn__FP5CLANK(CLANK *self);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(CLANK *player);
extern int PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(CLANK *player, int a, int b, int c, int d, float pitch);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern int GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(const VEC3 *a, const VEC3 *b);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rot);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(CLANK *player, const MATRIX4 *matrix);
extern void SetRot__20APEGDE_BoneComponentR4QUAT(BoneComponent *bone, QUAT *rot);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Matrix4Copy(MATRIX4 *out, const MATRIX4 *in)
{
    out->at.x = in->at.x;
    out->at.y = in->at.y;
    out->at.z = in->at.z;
    out->atW = in->atW;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->leftW = in->leftW;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->upW = in->upW;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->posW = in->posW;
}

static __inline__ void Vec3Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void QuatGetLeft(VEC3 *out, const QUAT *q)
{
    Vec3Set(out,
            1.0f - 2.0f * (q->y * q->y + q->z * q->z),
            2.0f * (q->x * q->y + q->z * q->w),
            2.0f * (q->x * q->z - q->y * q->w));
}

static __inline__ void QuatSet(QUAT *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

void CLANK_StrafeJointMod_Callback__FP4Moby(Moby *moby)
{
    CLANK *self = moby->sub->clank;
    State *state;
    BoneComponent *bone;
    int upright = 0;
    int strafing;
    int result;
    float pitch;

    AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(&self->translator, moby);
    CLANK_UpdateHeadTurn__FP5CLANK(self);
    state = self->states.state;
    if (state != &self->stateB98 && state != &self->stateAC8 && state != &self->stateAF4 && state != &self->stateAD8)
        upright = state != &self->stateD28;
    strafing = 0;
    if (self->strafing != 0)
        strafing = self->moveState != 14;

    pitch = 0.0f;
    if (self->weaponStates.state != &self->stateD54 && self->gadgetMode == 2) {
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) != 15) {
            if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 20)
                pitch = -0.174532935f;
            else if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) != 19 && WEAPON_GetCurrWeapMode__FP6PLAYER(self) != 13)
                WEAPON_GetCurrWeapMode__FP6PLAYER(self);
        }
    }

    result = PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(self, state == &self->stateC10, strafing, upright, 0, pitch);
    if (self->abilities & 2) {
        if (result == 1)
            SetActiveState__12StateMachineP5State(&self->states, &self->stateC10);
        else if (result == 0)
            SetActiveState__12StateMachineP5State(&self->states, &self->stateBF8);
    }

    bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
    if (self->turnPhase == 0 && self->turnAnim == MOBY_GetMobyAnim__FPC4Moby(self->moby)) {
        Vec3Copy(&self->startDir, &G_AtVector);
        Matrix4Copy(&self->startMatrix, &self->moby->matrix);
        self->turnPhase = 1;
    }
    if (self->turnPhase == 1) {
        if (self->turnAnim != MOBY_GetMobyAnim__FPC4Moby(self->moby)) {
            self->turnPhase = 2;
        } else if (bone != 0) {
            VEC3 dir;
            VEC3 pos;
            MATRIX3 turn;
            MATRIX4 matrix;
            float angle;

            QuatGetLeft(&dir, &bone->rot);
            angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->startDir, &dir, 0);
            if (GU_IsPointToLeft__H2Z4VEC3Z4VEC3_PCX01PCX11_b(&dir, &self->startDir))
                angle = -angle;
            Vec3Copy(&pos, &moby->matrix.pos);
            VEC_ConstructRotYMat3__FP7MATRIX3f(&turn, angle);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&matrix, &self->startMatrix, &turn);
            Vec3Copy(&matrix.pos, &pos);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            moby->matrix = matrix;
            QuatSet(&bone->rot, -0.5f, -0.5f, -0.5f, 0.5f);
            SetRot__20APEGDE_BoneComponentR4QUAT(bone, &bone->rot);
        }
    }
}
