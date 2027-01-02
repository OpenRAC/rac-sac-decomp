/* func_L01_00DA60 -- 320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the right stick and turns it into the turn and tilt input of the camera driver, scaled by
 * two settings of the player. A small movement counts as none, and so does a controller that is
 * not available. While the driver is locked, its drift around the target is switched off.
 * Behind the first request for the controller, a test looks at the first word of the driver and at
 * the controller; nothing reads its result. The compiler removed the test. In the retail code it
 * only shows in the upper half of the driver's address, which has a register of its own.
 */

typedef struct ControllerState {
    char pad_00[0x18];
    float rightX;                   /* 0x18 */
    float rightY;                   /* 0x1C */
} ControllerState;

typedef struct CameraDriver {
    int field_000;                  /* 0x000 */
    char pad_004[0x3C];
    unsigned long flags;            /* 0x040 */
    char pad_048[0x10C];
    float driftAzimuthScale;        /* 0x154 */
    char pad_158[0xD8];
    float field_230;                /* 0x230 */
    char pad_234[0x44];
    float turnInput;                /* 0x278 */
    float tiltInput;                /* 0x27C */
} CameraDriver;

typedef struct GlobalVars {
    char pad_00[0x28];
    float turnSensitivity;          /* 0x28 */
    float tiltSensitivity;          /* 0x2C */
} GlobalVars;

extern CameraDriver D_L01_002D5BA0;
extern GlobalVars *pGV;
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int context);

static __inline__ int GetFlag(unsigned long flags, int bit)
{
    unsigned char value = flags >> bit;

    return value & 1;
}

void func_L01_00DA60(void)
{
    ControllerState *state;
    int ignored;

    state = CONTROLLER_GetState__FUi(0x4A);
    ignored = D_L01_002D5BA0.field_000 != 0 || state == 0;
    if (GetFlag(D_L01_002D5BA0.flags, 18)) {
        D_L01_002D5BA0.driftAzimuthScale = 0.0f;
        D_L01_002D5BA0.field_230 = 1.0f;
    }
    state = CONTROLLER_GetState__FUi(0x4A);
    if (state != 0) {
        float x = state->rightX;
        float y;

        if (__builtin_fabsf(x) >= 0.25f) {
            D_L01_002D5BA0.turnInput = x * pGV->turnSensitivity * 50.2654824f * (1.0f / 25.0f) * (1.0f / 25.0f);
        } else {
            D_L01_002D5BA0.turnInput = 0.0f;
        }
        y = state->rightY;
        if (__builtin_fabsf(y) >= 0.15f) {
            D_L01_002D5BA0.tiltInput = y * -pGV->tiltSensitivity * 6.28318548f * (1.0f / 25.0f) * (1.0f / 25.0f);
        } else {
            D_L01_002D5BA0.tiltInput = 0.0f;
        }
    } else {
        D_L01_002D5BA0.turnInput = 0.0f;
        D_L01_002D5BA0.tiltInput = 0.0f;
    }
}
