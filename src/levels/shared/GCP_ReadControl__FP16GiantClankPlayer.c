/* GCP_ReadControl__FP16GiantClankPlayer -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the second controller port for Giant Clank: buttons, whether the player
 * gave any input, and the direction and strength of the requested movement.
 */

#define CONTROL_PAD 2
#define PAD_DPAD 0xF

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MATRIX3 {
    float m[3][3];
} MATRIX3;

typedef struct ControllerState {
    int buttons;            /* 0x00 */
} ControllerState;

typedef struct GlobalVars {
    char pad_00[0x40];
    unsigned short unk_40;  /* 0x40 */
    unsigned short unk_42;  /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsPtr {
    GlobalVars *p;
} GlobalVarsPtr;

typedef struct GiantClankPlayer {
    char pad_000[0xAB4];
    MATRIX3 basis;          /* 0xAB4 */
    char pad_AD8[0xB34 - 0xAD8];
    int buttonsHeld;        /* 0xB34 */
    int buttonsPressed;     /* 0xB38 */
    float moveStrength;     /* 0xB3C */
    VEC2 moveDirection;     /* 0xB40 */
    float moveYaw;          /* 0xB48 */
    unsigned char hasInput; /* 0xB4C */
} GiantClankPlayer;

extern GlobalVarsPtr pGV;

extern float fabsf(float x);
extern int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int pad);
extern float CONTROLLER_GetWorldStickX__FPC15ControllerState(const ControllerState *state);
extern float CONTROLLER_GetWorldStickY__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern float GCP_GetControlDirection__FP4VEC2PC7MATRIX3ff(VEC2 *out, const MATRIX3 *basis, float x, float y);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC2(const GiantClankPlayer *self, const VEC2 *direction);

typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ Bool8 IsNearZero(float value)
{
    Bool8 result;

    result.value = fabsf(value) <= 0.00001f;
    return result;
}

static __inline__ int GetButtonsHeld(const ControllerState *state)
{
    return state != 0 ? state->buttons : 0;
}

void GCP_ReadControl__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    ControllerState *state;
    float x;
    float y;

    self->buttonsPressed = CONTROLLER_GetButtonsPressed__FUi(CONTROL_PAD);
    state = CONTROLLER_GetState__FUi(CONTROL_PAD);
    self->buttonsHeld = GetButtonsHeld(state);

    self->hasInput = 0;
    if (pGV.p->unk_42 != 0 || (CONTROLLER_GetButtonsPressed__FUi(CONTROL_PAD) & 0x3000)) {
        self->hasInput = 1;
    }

    x = CONTROLLER_GetWorldStickX__FPC15ControllerState(state);
    y = CONTROLLER_GetWorldStickY__FPC15ControllerState(state);
    if (pGV.p->unk_40 == 0 && !(IsNearZero(x).value && IsNearZero(y).value)) {
        self->hasInput = 1;
    }

    if (CONTROLLER_GetWorldButtonLeft__FUi(self->buttonsHeld)) {
        x -= 1.0f;
    }
    if (CONTROLLER_GetWorldButtonRight__FUi(self->buttonsHeld)) {
        x += 1.0f;
    }
    if (self->buttonsHeld & 8) {
        y += 1.0f;
    }
    if (self->buttonsHeld & 4) {
        y -= 1.0f;
    }
    if (pGV.p->unk_40 != 0 && (self->buttonsHeld & PAD_DPAD)) {
        self->hasInput = 1;
    }

    self->moveStrength = GCP_GetControlDirection__FP4VEC2PC7MATRIX3ff(&self->moveDirection, &self->basis, x, y);
    self->moveYaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC2(self, &self->moveDirection);
}
