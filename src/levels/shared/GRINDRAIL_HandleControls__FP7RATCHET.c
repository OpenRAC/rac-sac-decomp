/* GRINDRAIL_HandleControls__FP7RATCHET -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pad while the player grinds a rail: picks the side to lean to, starts
 * jumps, rail switches and crouches, and blends to the matching lean animation.
 */

typedef struct Moby Moby;

typedef struct RATCHET {
    char pad_000[0x260];
    Moby *moby;              /* 0x260 */
    char pad_264[0x158];
    unsigned int anim;       /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short substate; /* 0xABA */
    char pad_ABC[0x25C];
    Moby *rail;              /* 0xD18 */
    char pad_D1C[0x1C];
    int nextSubstate;        /* 0xD38 */
    int pathIndex;           /* 0xD3C */
    char pad_D40[0x18];
    int lean;                /* 0xD58, 0 none, 1 left, 2 right */
} RATCHET;

typedef struct ControllerState {
    unsigned int buttons; /* 0x0 */
} ControllerState;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42; /* 0x42 */
} GlobalVars;

extern unsigned char D_L03_003DDE10;
extern unsigned int D_L03_002D37C8[];
extern GlobalVars *pGV;
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int player);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern float CONTROLLER_GetWorldStickX__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void GetAnimLean(const RATCHET *self, int *lean)
{
    if (self->anim == 0x43) {
        *lean = 1;
    } else if (self->anim == 0x44) {
        *lean = 2;
    } else {
        *lean = 0;
    }
}

void GRINDRAIL_HandleControls__FP7RATCHET(RATCHET *self)
{
    if (self->rail) {
        unsigned int held;
        unsigned int pressed;
        float stick;

        if (D_L03_003DDE10) {
            held = 0;
            stick = 0.0f;
            pressed = 0;
        } else {
            ControllerState *state = CONTROLLER_GetState__FUi(8);

            pressed = CONTROLLER_GetButtonsPressed__FUi(8);
            held = 0;
            if (state) {
                held = state->buttons;
            }
            stick = CONTROLLER_GetWorldStickX__FPC15ControllerState(state);
        }

        if (stick < -0.5f || CONTROLLER_GetWorldButtonLeft__FUi(held)) {
            self->lean = 1;
        } else if (stick > 0.5f || CONTROLLER_GetWorldButtonRight__FUi(held)) {
            self->lean = 2;
        } else {
            self->lean = 0;
        }

        if ((pressed & 0x80) || (pGV->unk_42 && (pressed & 0x100))) {
            if (self->substate == 1 || self->substate == 6) {
                if (self->lean) {
                    self->nextSubstate = 10;
                } else {
                    self->nextSubstate = 3;
                }
            }
        }

        if (self->substate == 1) {
            if (pressed & 0x20) {
                self->nextSubstate = 6;
            } else {
                int animLean;

                GetAnimLean(self, &animLean);
                if (self->lean != animLean) {
                    self->anim = D_L03_002D37C8[self->lean];
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, self->anim, 0.25f, 0, 1, 0.0f);
                }
            }
        }
    }
}
