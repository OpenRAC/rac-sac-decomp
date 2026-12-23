/* RATCHET_CheckDoubleJump__FP7RATCHET -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a double jump when the jump button is pressed while one is still possible.
 * Returns whether it began.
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
    char pad_AD8[0x30];
    int jumpType;                           /* 0xB08 */
} RATCHET;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;             /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *vars; } GlobalVarsRef;
extern GlobalVarsRef pGV;
extern void PLAYER_UpdateMovement__FP6PLAYER(RATCHET *self);

/* Counts a timer down; false once it has run out. */
static __inline__ unsigned char CountDown(float *timer)
{
    if (*timer > 0.0f) {
        *timer -= 1.0f;
        return 1;
    }
    return 0;
}

int RATCHET_CheckDoubleJump__FP7RATCHET(RATCHET *self)
{
    if (self->doubleJumpTime != 0.0f) {
        const Controls *controls = &self->controls;

        if ((self->jumpType == 1 || (self->jumpType == 2 && CountDown(&self->doubleJumpTime)))
            && ((controls->pressed & 0x80) || (pGV.vars->altControls && (controls->pressed & 0x100)))) {
            self->nextState = 6;
            PLAYER_UpdateMovement__FP6PLAYER(self);
            return 1;
        }
    }
    return 0;
}
