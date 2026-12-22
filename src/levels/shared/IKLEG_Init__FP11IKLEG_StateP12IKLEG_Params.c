/* IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the inverse kinematics of a leg: keeps a copy of its parameters, clears
 * the solver state and attaches a manipulator to the hip, knee and ankle joints.
 */

typedef struct IKLEG_Params {
    int side;                       /* 0x00 */
    unsigned int hipJoint;          /* 0x04 */
    unsigned int kneeJoint;         /* 0x08 */
    unsigned int ankleJoint;        /* 0x0C */
    int values[18];
} IKLEG_Params;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct IKLEG_State {
    IKLEG_Params params;            /* 0x000 */
    float bendWeight;               /* 0x058 */
    float footWeight;               /* 0x05C */
    char pad_60[0x24];
    float bendTarget;               /* 0x084 */
    float footTarget;               /* 0x088 */
    char pad_8C[0x64];
    ANIM_Manipulator hip;           /* 0x0F0 */
    ANIM_Manipulator knee;          /* 0x124 */
    ANIM_Manipulator ankle;         /* 0x158 */
} IKLEG_State;

extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
                                                           unsigned int joint, unsigned int mode);

void IKLEG_Init__FP11IKLEG_StateP12IKLEG_Params(IKLEG_State *state, IKLEG_Params *params)
{
    state->params = *params;
    state->bendTarget = 0.0f;
    state->bendWeight = 0.0f;
    state->footTarget = 0.0f;
    state->footWeight = 0.0f;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->hip, state->params.hipJoint, 1);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->ankle, state->params.ankleJoint, 1);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->knee, state->params.kneeJoint, 1);
}
