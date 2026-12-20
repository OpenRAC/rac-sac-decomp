/* GCSHIP_ReadControl__Fv -- 512 bytes. LEVEL24.REL 0x0FC210 (2 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x6C; 5 of 128 words differ.
 * Only the placement of a few early instructions differs. In retail the
 * pad-bits store comes first and the float constant for the sign is
 * materialised before the global-variable pointer load; in the attempt the
 * pointer's high half is scheduled ahead of the store and the constant
 * afterward, so the pointer relocation also moves. Class: instruction
 * scheduling.
 *
 * Advances a countdown, reads the pad bits and stick, and once the
 * countdown expires turns the stick or pad direction into a clamped,
 * normalised stick vector stored in the ship rig.
 *
 * Reopen with the global-variables pointer typed or declared as in sibling
 * ship functions, or with the sign selection and bits store reordered
 * around the pointer read, since source-order variants alone did not move
 * it.
 */
extern float sqrtf(float x);
extern float fabsf(float x);

typedef struct {
    char pad_00[0x124];
    unsigned int bits;    /* 0x124 */
    unsigned int pressed; /* 0x128 */
    float f12C;
    float f130;
    float f134;
    char pad_138[4];
    float timer;          /* 0x13C */
} Rig;

typedef struct {
    unsigned int bits;
} ControllerState;

typedef struct {
    char pad_00[8];
    unsigned int flags;
} GlobalVars;

extern Rig g_gcship;
extern GlobalVars *pGV;

extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int index);
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int index);
extern float CONTROLLER_GetWorldStickX__FPC15ControllerState(const ControllerState *state);
extern float CONTROLLER_GetWorldStickY__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int bits);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int bits);

void GCSHIP_ReadControl__Fv(void)
{
    unsigned int bits;
    ControllerState *state;
    int done;
    float sx;
    float sy;
    float dx;
    float dy;
    float len2;
    float len;
    float inv;
    float m;
    float a;
    float b;

    g_gcship.timer = g_gcship.timer - 1.0f;
    g_gcship.pressed = CONTROLLER_GetButtonsPressed__FUi(2);
    state = CONTROLLER_GetState__FUi(2);
    bits = state ? state->bits : 0;
    g_gcship.bits = bits;
    if (pGV->flags & 1)
        sx = 1.0f;
    else
        sx = -1.0f;
    g_gcship.f134 = 0;
    done = g_gcship.timer <= g_gcship.f134;
    if ((unsigned char)done) {
        dx = CONTROLLER_GetWorldStickX__FPC15ControllerState(state);
        dy = CONTROLLER_GetWorldStickY__FPC15ControllerState(state);
        if (CONTROLLER_GetWorldButtonLeft__FUi(bits))
            dx = -1.0f;
        else if (CONTROLLER_GetWorldButtonRight__FUi(bits))
            dx = 1.0f;
        if (bits & 4)
            dy = -1.0f;
        else if (bits & 8)
            dy = 1.0f;
        sy = sx * dy;
        dy = -dx;
        len2 = dy * dy + sy * sy;
        if (len2 > 1.0000001111620804e-06f) {
            len = sqrtf(len2);
            inv = 1.0f / len;
            a = 1.0f - len;
            b = len + 1.0f;
            m = (b - fabsf(a)) * 0.5f;
            g_gcship.f12C = dy * inv;
            g_gcship.f130 = sy * inv;
            g_gcship.f134 = m;
        }
    }
}
