/* GCSHIP_ReadControl__Fv -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pad for the ship. Counts the control delay down, stores the buttons,
 * and once the delay is over turns the stick, or the direction buttons, into a
 * unit direction and a strength of at most one. The vertical axis follows the
 * player's inversion option.
 */

typedef struct ControllerState {
    unsigned int buttons;           /* 0x00 */
} ControllerState;

typedef struct GCSHIP {
    char pad_000[0x124];
    unsigned int buttons;           /* 0x124 */
    unsigned int pressed;           /* 0x128 */
    float steerX;                   /* 0x12C */
    float steerY;                   /* 0x130 */
    float steerStrength;            /* 0x134 */
    char pad_138[4];
    float controlDelay;             /* 0x13C */
} GCSHIP;

typedef struct GlobalVars {
    char pad_00[8];
    unsigned int options;           /* 0x08 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

typedef struct GCSHIP_Holder {
    GCSHIP ship;                    /* 0x00 */
} GCSHIP_Holder;

extern GCSHIP_Holder g_gcship;
extern GlobalVarsRef pGV;
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int player);
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int player);
extern float CONTROLLER_GetWorldStickX__FPC15ControllerState(const ControllerState *state);
extern float CONTROLLER_GetWorldStickY__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);

/* The smaller of two values, without a branch. */
static __inline__ float Min(float a, float b)
{
    float difference = b - a;
    float sum = a + b;

    return (sum - fabsf(difference)) * 0.5f;
}

static __inline__ int IsTrue(unsigned char value)
{
    return value;
}

void GCSHIP_ReadControl__Fv(void)
{
    ControllerState *state;
    unsigned int buttons;
    float vertical;

    g_gcship.ship.controlDelay = g_gcship.ship.controlDelay - 1.0f;
    g_gcship.ship.pressed = CONTROLLER_GetButtonsPressed__FUi(2);
    state = CONTROLLER_GetState__FUi(2);
    buttons = state ? state->buttons : 0;
    g_gcship.ship.buttons = buttons;
    if (pGV.vars->options & 1)
        vertical = 1.0f;
    else
        vertical = -1.0f;
    g_gcship.ship.steerStrength = 0.0f;
    if (IsTrue(g_gcship.ship.controlDelay <= g_gcship.ship.steerStrength)) {
        float x = CONTROLLER_GetWorldStickX__FPC15ControllerState(state);
        float y = CONTROLLER_GetWorldStickY__FPC15ControllerState(state);
        float steerX;
        float steerY;
        float length2;

        if (CONTROLLER_GetWorldButtonLeft__FUi(buttons))
            x = -1.0f;
        else if (CONTROLLER_GetWorldButtonRight__FUi(buttons))
            x = 1.0f;
        if (buttons & 4)
            y = -1.0f;
        else if (buttons & 8)
            y = 1.0f;
        steerY = vertical * y;
        steerX = -x;
        length2 = steerX * steerX + steerY * steerY;
        if (length2 > 1.0000001111620804e-06f) {
            float length = sqrtf(length2);
            float scale = 1.0f / length;
            float strength = Min(length, 1.0f);

            g_gcship.ship.steerX = steerX * scale;
            g_gcship.ship.steerY = steerY * scale;
            g_gcship.ship.steerStrength = strength;
        }
    }
}
