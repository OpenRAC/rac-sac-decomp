/* RATCHET_JumpCheckForGlide__FP7RATCHET -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts gliding when Ratchet is falling from a double jump with the jump button held
 * and has the gear for it. Returns whether the glide began.
 */

typedef struct Controls {
    char pad_00[0x10];
    float direction;                        /* 0x10 */
    unsigned int held;                      /* 0x14 */
    unsigned int pressed;                   /* 0x18 */
    float stickX;                           /* 0x1C */
    float stickY;                           /* 0x20 */
    int port;                               /* 0x24 */
} Controls;

typedef struct RATCHET {
    char pad_000[0x80];
    Controls controls;                      /* 0x080 */
    char pad_0A8[0xA0E];
    short nextState;                        /* 0xAB6 */
    char pad_AB8[0x1C];
    float doubleJumpTime;                   /* 0xAD4 */
    char pad_AD8[8];
    float field_AE0;                        /* 0xAE0 */
    char pad_AE4[8];
    float glideDelay;                       /* 0xAEC */
    char pad_AF0[0x18];
    int jumpType;                           /* 0xB08 */
    char pad_B0C[0x88];
    int canGlide;                           /* 0xB94 */
} RATCHET;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;             /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *vars; } GlobalVarsRef;
extern GlobalVarsRef pGV;

int RATCHET_JumpCheckForGlide__FP7RATCHET(RATCHET *self)
{
    const Controls *controls = &self->controls;

    if (self->jumpType == 2 && self->doubleJumpTime <= 0.0f && self->field_AE0 <= 0.0f) {
        self->glideDelay -= 1.0f;
        if (self->glideDelay <= 0.0f && ((controls->held & 0x80) || (pGV.vars->altControls && (controls->held & 0x100))) && self->canGlide) {
            self->nextState = 13;
            return 1;
        }
    }
    return 0;
}
