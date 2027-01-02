/* func_L01_1826C0 -- 280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Watches the button that leaves the first-person view and moves the view
 * to its closing states.
 */

typedef struct PLAYER {
    char pad_000[0x98];
    unsigned int buttons;                                 /* 0x098 */
    char pad_09C[0x580];
    int viewState;                                        /* 0x61C */
    char pad_620[0x8C];
    int viewFlags;                                        /* 0x6AC */
    char pad_6B0[0x20];
    float field_6D0;                                      /* 0x6D0 */
    char pad_6D4[0x4];
    float field_6D8;                                      /* 0x6D8 */
    char pad_6DC[0x4];
    float fade;                                           /* 0x6E0 */
    float fadeSpeed;                                      /* 0x6E4 */
} PLAYER;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

static __inline__ unsigned char IsExitHeld(const PLAYER *self)
{
    return self->viewFlags & 1;
}

void func_L01_1826C0(PLAYER *self)
{
    int pressed = 0;

    if (self->buttons & 0x800) {
        if (!IsExitHeld(self)) {
            self->viewFlags |= 1;
            pressed = 1;
            HUDSOUND_Play__F9eHUDSOUND(7);
        }
    } else {
        self->viewFlags &= ~1;
    }
    switch (self->viewState) {
    case 1:
        if (pressed && self->fade >= 0.5f) {
            self->viewState = 4;
        }
        break;
    case 2:
        if (pressed) {
            self->viewState = 3;
            self->fadeSpeed = 1.0f / (0.3f * 25.0f);
            self->field_6D0 = self->field_6D8;
            self->fade = 0.0f;
        }
        break;
    case 3:
        if (self->fade >= 1.0f) {
            self->viewState = 4;
        }
        break;
    }
}
