/* RATCHET_ControlsGetWorldDir__FP7RATCHET -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the stick and direction buttons into a world direction, and keeps
 * track of whether the controls are in strafing mode.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct GlobalVars {
    char pad_00[0x40];
    unsigned short field_40; /* 0x40 */
    unsigned short field_42; /* 0x42 */
} GlobalVars;

typedef struct PLR_FLAGS {
    unsigned int field_00 : 20;     /* 0x00 */
    unsigned int strafing : 1;
    unsigned int field_00_21 : 7;
    unsigned char followCamera : 1;
    unsigned int field_00_29 : 3;
    unsigned int field_04;          /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    unsigned char field_0C_0 : 1;   /* 0x0C */
    unsigned char alwaysStrafe : 1;
    unsigned int field_0C_2 : 30;
} PLR_FLAGS;

typedef struct RATCHET {
    char pad_000[0x80];
    VEC4 worldDir;                   /* 0x080 */
    char pad_090[4];
    unsigned int buttons;            /* 0x094 */
    char pad_098[4];
    float stickX;                    /* 0x09C */
    float stickY;                    /* 0x0A0 */
    char pad_0A4[0x264 - 0xA4];
    PLR_FLAGS flags;                 /* 0x264 */
    char pad_274[0x278 - 0x274];
    unsigned long long field_278;    /* 0x278 */
    char pad_280[0x3F6 - 0x280];
    unsigned char field_3F6;         /* 0x3F6 */
    char pad_3F7[0xAB4 - 0x3F7];
    short state;                     /* 0xAB4 */
} RATCHET;

typedef void (*CameraUpdate)(void);

typedef struct GlobalVarsHolder {
    GlobalVars *vars;
} GlobalVarsHolder;

extern GlobalVarsHolder pGV;
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern CameraUpdate CAMERA_GetSystemUpdate__F14CameraSystemID(int system);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern int RATCHET_GetWorldDir__FP7RATCHETR4VEC4ff(RATCHET *self, VEC4 *dir, float x, float y);

static __inline__ int IsStrafing(const PLR_FLAGS *flags)
{
    return flags->strafing;
}

static __inline__ int IsFollowCamera(const PLR_FLAGS *flags)
{
    return flags->followCamera;
}

static __inline__ int IsSystemUpdate(int system)
{
    return CAMERA_GetSystemUpdate__F14CameraSystemID(system) == CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv;
}

/* Drops the strafing flag unless the driver's camera follows the player. */
static __inline__ void LimitStrafing(RATCHET *self, unsigned char driverCamera)
{
    if (!driverCamera || self->state == 1) {
        self->flags.strafing = 0;
    }
}

int RATCHET_ControlsGetWorldDir__FP7RATCHET(RATCHET *self)
{
    VEC4 *dir = &self->worldDir;
    unsigned int buttons = self->buttons;
    float x = self->stickX;
    float y = self->stickY;
    int wasStrafing = IsStrafing(&self->flags);

    if (self->state != 0x3E) {
        if (CONTROLLER_GetWorldButtonLeft__FUi(buttons)) {
            x = 1.0f;
        } else if (CONTROLLER_GetWorldButtonRight__FUi(buttons)) {
            x = -1.0f;
        }
        if (buttons & 4) {
            y = 1.0f;
        } else if (buttons & 8) {
            y = -1.0f;
        }
        if (self->flags.alwaysStrafe || pGV.vars->field_42 || (buttons & 0x3000)) {
            self->flags.strafing = 1;
            if (pGV.vars->field_40) {
                if (y < 0.01f) {
                    self->buttons |= 8;
                }
            } else if (buttons & 8) {
                self->stickY = -1.0f;
            }
        } else if (buttons & 0xF) {
            self->flags.strafing = pGV.vars->field_40;
        } else if (__builtin_fabsf(x) > 0.01f || __builtin_fabsf(y) > 0.01f) {
            self->flags.strafing = pGV.vars->field_40 == 0;
        }
    }
    LimitStrafing(self, IsFollowCamera(&self->flags) && IsSystemUpdate(0));
    if (!wasStrafing && IsStrafing(&self->flags)) {
        self->field_3F6 = 0;
    }
    return RATCHET_GetWorldDir__FP7RATCHETR4VEC4ff(self, dir, x, y);
}
