/* QWARK_PostUpdate__FP6PLAYER -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Last update step of the player as Qwark in one frame: pushes him out of the world,
 * eases the falling speed and the height, turns him and moves his legs onto the ground.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX3 { float m[3][4]; } MATRIX3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct IKLEG_State { char pad_000[0x18C]; } IKLEG_State;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0xF8];
    EasedValue moveSpeed;                   /* 0x134 */
    char pad_14C[0x88];
    EasedValue easedHeight;                 /* 0x1D4 */
    char pad_1EC[0x78];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x38];
    float heightOffset;                     /* 0x2A0 */
    char pad_2A4[0xA0];
    int state;                              /* 0x344 */
    char pad_348[0x430];
    IKLEG_State leg[2];                     /* 0x778 */
    unsigned char adjustHeight;             /* 0xA90 */
} PLAYER;

extern const float D_L18_0021467C;
extern void QWARK_CollisionSphere__FP6PLAYERffii(PLAYER *player, float radius, float height, int flags, int unused);

extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration,
    float deceleration, float maxSpeed);

extern void PLAYER_UpdateOrientation__FP6PLAYER(PLAYER *player);
extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern void IKLEG_EnableManipulators__FP11IKLEG_Stateb(IKLEG_State *leg, unsigned char enable);
extern unsigned char IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(IKLEG_State *leg);
extern void VEC_TransposeMat4ToMat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void IKLEG_UpdateLeg__FP11IKLEG_StatebfP7MATRIX3(IKLEG_State *leg, unsigned char onGround, float time, MATRIX3 *m);
extern void IKLEG_AdjustHeightOffset__FP12IK2LEG_StatePff(IKLEG_State *legs, float *offset, float time);

void QWARK_PostUpdate__FP6PLAYER(PLAYER *player)
{
    MATRIX3 toLocal;

    QWARK_CollisionSphere__FP6PLAYERffii(player, 2.0f, 1.5f, 0x68, 0);
    if (player->flags & 2) {
        GU_AccelDescelFrameCorrect__FPffT0fff(&player->easedHeight.value, player->easedHeight.target,
            &player->easedHeight.speed, player->easedHeight.acceleration, player->easedHeight.deceleration,
            player->easedHeight.maxSpeed);
        player->pos.y = player->easedHeight.value;
    }
    PLAYER_UpdateOrientation__FP6PLAYER(player);
    GU_AccelDescelFrameCorrect__FPffT0fff(&player->moveSpeed.value, player->moveSpeed.target, &player->moveSpeed.speed,
        player->moveSpeed.acceleration, player->moveSpeed.deceleration, player->moveSpeed.maxSpeed);
    if (player->pos.y < D_L18_0021467C) {
        player->pos.y = D_L18_0021467C;
    }
    player->flags |= 0x80000000;
    if (player->state != 20) {
        HUD_HideAmmoCounter__FUi(1);
    }
    IKLEG_EnableManipulators__FP11IKLEG_Stateb(&player->leg[0], player->flags & 1);
    IKLEG_EnableManipulators__FP11IKLEG_Stateb(&player->leg[1], player->flags & 1);
    if (IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(&player->leg[0])
        || IKLEG_AreManipulatorsEnabled__FP11IKLEG_State(&player->leg[1])) {
        VEC_TransposeMat4ToMat3__FP7MATRIX3PC7MATRIX4(&toLocal, (const MATRIX4 *)player);
        IKLEG_UpdateLeg__FP11IKLEG_StatebfP7MATRIX3(&player->leg[0], player->flags & 1, 0.016666668f, &toLocal);
        IKLEG_UpdateLeg__FP11IKLEG_StatebfP7MATRIX3(&player->leg[1], player->flags & 1, 0.016666668f, &toLocal);
        if (player->adjustHeight) {
            IKLEG_AdjustHeightOffset__FP12IK2LEG_StatePff(player->leg, &player->heightOffset, 0.016666668f);
        }
    }
}
