/* PLAYER_ControlsGetWorldDir__FP6PLAYER -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player's stick or direction buttons into a world direction and
 * returns its strength, 0 inside the dead zone and at most 1. Also updates
 * the flag in bit 20 of 0x264 from the global settings and the kind of input.
 */

typedef struct {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct {
    char pad_00[0x80];
    VEC4 worldDir;              /* 0x80 */
    char pad_90[0x04];
    unsigned int buttons;       /* 0x94 */
    char pad_98[0x04];
    float stickX;               /* 0x9C */
    float stickY;               /* 0xA0 */
    char pad_A4[0x1C0];
    unsigned int unk_264 : 20;  /* 0x264 */
    unsigned int flag_20 : 1;
    unsigned int unk_266 : 11;
    char pad_268[0x08];
    int unk_270;                /* 0x270 */
} PLAYER;

typedef struct {
    char pad_00[0x40];
    unsigned short unk_40;      /* 0x40 */
    unsigned short unk_42;      /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int buttons);
extern void PLAYER_GetWorldDir__FP6PLAYERR4VEC4ff(PLAYER *self, VEC4 *out, float x, float y);
extern float sqrtf(float x);

float PLAYER_ControlsGetWorldDir__FP6PLAYER(PLAYER *self)
{
    VEC4 *worldDir = &self->worldDir;
    unsigned int buttons = self->buttons;
    float x = self->stickX;
    float y = self->stickY;
    float strength;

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

    if ((self->unk_270 & 2) || pGV->unk_42 != 0 || (buttons & 0x3000)) {
        self->flag_20 = 1;
    } else if (buttons & 0xF) {
        self->flag_20 = pGV->unk_40;
    } else if (__builtin_fabsf(x) > 0.01f || __builtin_fabsf(y) > 0.01f) {
        self->flag_20 = pGV->unk_40 == 0;
    }

    PLAYER_GetWorldDir__FP6PLAYERR4VEC4ff(self, worldDir, x, y);
    strength = 0.0f;
    if (x != 0.0f || y != 0.0f) {
        strength = sqrtf(x * x + y * y);
        if (strength > 1.0f) {
            strength = 1.0f;
        }
        if (strength < 0.15f) {
            return 0.0f;
        }
    }
    return strength;
}
