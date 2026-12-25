/* RATCHET_CheckJumpBuffer__FP7RATCHET -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the jump buffer runs, a jump press starts the jump and is consumed;
 * otherwise the buffer counts down. Returns whether a jump was started.
 */

typedef struct Controls {
    char pad_00[0x18];
    unsigned int pressed;       /* 0x18 */
} Controls;

typedef struct RATCHET {
    char pad_00[0x80];
    Controls controls;          /* 0x80 */
    char pad_9C[0xAB6 - 0x9C];
    short nextState;            /* 0xAB6 */
    char pad_AB8[0xAE0 - 0xAB8];
    float jumpBuffer;           /* 0xAE0 */
} RATCHET;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altButtons;  /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;
} GlobalVarsRef;

extern GlobalVarsRef pGV;

int RATCHET_CheckJumpBuffer__FP7RATCHET(RATCHET *self)
{
    Controls *controls = &self->controls;

    if (self->jumpBuffer > 0.0f) {
        if ((controls->pressed & 0x80) || (pGV.vars->altButtons != 0 && (controls->pressed & 0x100))) {
            self->nextState = 3;
            controls->pressed &= ~0x80;
            if (pGV.vars->altButtons != 0) {
                controls->pressed &= ~0x100;
            }
            return 1;
        }
        self->jumpBuffer -= 1.0f;
    }
    return 0;
}
