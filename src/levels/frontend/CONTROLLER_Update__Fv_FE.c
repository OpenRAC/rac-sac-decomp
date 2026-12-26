/* CONTROLLER_Update__Fv -- 1188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the gamepad once per frame: converts the raw buttons and the two analog sticks to the form the
 * game uses, with a dead zone, works out which directions were just pressed with the left stick, and
 * presses the start button by itself after nobody has touched the gamepad for a long time. The retail
 * code also tests the upper limit of a stick byte a second time.
 */

typedef struct Stick { float x, y; } Stick;

typedef struct RawPad {
    char pad_00[0xC];
    unsigned int buttons;                   /* 0x0C */
    char pad_10[0xC];
    float leftX, leftY;                     /* 0x1C */
    float rightX, rightY;                   /* 0x24 */
} RawPad;

typedef struct PadState {
    unsigned int buttons;                   /* 0x00 */
    unsigned int previousButtons;           /* 0x04 */
    unsigned int leftX, leftY;              /* 0x08, 0 to 255 */
    Stick left;                             /* 0x10, -1 to 1 */
    Stick right;                            /* 0x18 */
} PadState;

extern RawPad *D_FE_00140C60;
extern PadState D_FE_00140C68;
extern PadState D_FE_00140C88;
extern unsigned int D_FE_00140CA8;
extern unsigned int D_FE_000F4E08;
extern Stick D_FE_0013F9C8;
extern Stick D_FE_0013F9D0;
extern unsigned int g_analogToDpadContinouslyPressedMask;
extern unsigned int g_analogToDpadButtonsPressed;
extern unsigned int CONTROLLER_TranslateAnalogToDpad__Fff(float x, float y);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static __inline__ unsigned int StickToByte(float value)
{
    float byte = value * 128.0f * 1.25f + 128.0f;

    return (byte < 255.0f ? byte : 255.0f) > 0.0f ? (byte < 255.0f ? byte : 255.0f) : 0.0f;
}

static __inline__ unsigned int TranslateButtons(unsigned int raw)
{
    unsigned int buttons = 0;

    if (raw & 1) {
        buttons |= 4;
    }
    if (raw & 2) {
        buttons |= 8;
    }
    if (raw & 4) {
        buttons |= 1;
    }
    if (raw & 8) {
        buttons |= 2;
    }
    if (raw & 0x10) {
        buttons |= 0x10;
    }
    if (raw & 0x20) {
        buttons |= 0x20;
    }
    if (raw & 0x40) {
        buttons |= 0x40;
    }
    if (raw & 0x80) {
        buttons |= 0x80;
    }
    if (raw & 0x100) {
        buttons |= 0x100;
    }
    if (raw & 0x200) {
        buttons |= 0x200;
    }
    if (raw & 0x400) {
        buttons |= 0x1000;
    }
    if (raw & 0x800) {
        buttons |= 0x2000;
    }
    if (raw & 0x1000) {
        buttons |= 0x4000;
    }
    if (raw & 0x2000) {
        buttons |= 0x8000;
    }
    if (raw & 0x4000) {
        buttons |= 0x400;
    }
    if (raw & 0x8000) {
        buttons |= 0x800;
    }
    return buttons;
}

static __inline__ void CopyInput(PadState *out, const PadState *in)
{
    out->buttons = in->buttons;
    out->leftX = in->leftX;
    out->leftY = in->leftY;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
}

void CONTROLLER_Update__Fv(void)
{
    unsigned int previous, pressed;
    PadState *state;
    float value;

    state = &D_FE_00140C68;
    state->previousButtons = state->buttons;
    state->buttons = TranslateButtons(D_FE_00140C60->buttons);
    state->leftX = StickToByte(D_FE_00140C60->leftX);
    state->leftY = StickToByte(D_FE_00140C60->leftY);
    state->left.x = D_FE_00140C60->leftX;
    state->left.y = D_FE_00140C60->leftY;
    if (EeAbs(state->left.x) >= D_FE_0013F9C8.x) {
        if (state->left.x >= 0.0f) {
            value = state->left.x - D_FE_0013F9C8.x;
        } else {
            value = state->left.x + D_FE_0013F9C8.x;
        }
        state->left.x = value / (1.0f - D_FE_0013F9C8.x);
    } else {
        state->left.x = 0.0f;
    }
    if (EeAbs(state->left.y) >= D_FE_0013F9C8.y) {
        if (state->left.y >= 0.0f) {
            value = state->left.y - D_FE_0013F9C8.y;
        } else {
            value = state->left.y + D_FE_0013F9C8.y;
        }
        state->left.y = value / (1.0f - D_FE_0013F9C8.y);
    } else {
        state->left.y = 0.0f;
    }
    state->right.x = D_FE_00140C60->rightX;
    state->right.y = D_FE_00140C60->rightY;
    if (EeAbs(state->right.x) >= D_FE_0013F9D0.x) {
        if (state->right.x >= 0.0f) {
            value = state->right.x - D_FE_0013F9D0.x;
        } else {
            value = state->right.x + D_FE_0013F9D0.x;
        }
        state->right.x = value / (1.0f - D_FE_0013F9D0.x);
    } else {
        state->right.x = 0.0f;
    }
    if (EeAbs(state->right.y) >= D_FE_0013F9D0.y) {
        if (state->right.y >= 0.0f) {
            value = state->right.y - D_FE_0013F9D0.y;
        } else {
            value = state->right.y + D_FE_0013F9D0.y;
        }
        state->right.y = value / (1.0f - D_FE_0013F9D0.y);
    } else {
        state->right.y = 0.0f;
    }
    pressed = CONTROLLER_TranslateAnalogToDpad__Fff(state->left.x, state->left.y);
    previous = g_analogToDpadContinouslyPressedMask;
    g_analogToDpadContinouslyPressedMask = pressed;
    g_analogToDpadButtonsPressed = pressed & ~previous;
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        return;
    }
    if (D_FE_00140C88.buttons == state->buttons && D_FE_00140C88.leftX == state->leftX && D_FE_00140C88.leftY == state->leftY && D_FE_00140C88.right.x == state->right.x && D_FE_00140C88.right.y == state->right.y && D_FE_00140C88.left.x == state->left.x && D_FE_00140C88.left.y == state->left.y) {
        D_FE_00140CA8++;
        if (D_FE_00140CA8 > D_FE_000F4E08) {
            D_FE_00140CA8 = 0;
            state->buttons |= 0x400;
        }
    } else {
        CopyInput(&D_FE_00140C88, state);
        D_FE_00140CA8 = 0;
    }
}
