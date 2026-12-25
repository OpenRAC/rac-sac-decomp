/* func_001029D0 -- 268 bytes.
 *
 * A function of the boot executable at 0x001029D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Draws one frame of the loading screen once it is set up: swaps the display
 * buffers, moves the fade level by its step and clamps it to 0..255, draws
 * either the turning picture or the model with the given matrix, then the fade
 * quad. When bit 38 of the flags at 0x38 of the shared state is set, it is
 * cleared and the fade turns down. The result of func_001769E8 is not used.
 */

typedef struct SharedState
{
    char pad_00[0x38];
    unsigned long long low : 38;        /* 0x38 */
    unsigned long long fade_out : 1;
    unsigned long long high : 25;
} SharedState;

typedef struct Screen
{
    unsigned char ready;                /* 0x00 */
    char pad_01[3];
    int has_model;                      /* 0x04 */
    unsigned char buffer;               /* 0x08 */
    char pad_09[0xF];
    unsigned char fade;                 /* 0x18 */
    signed char fade_step;              /* 0x19 */
    char pad_1A[6];
    char buffers[0x230];                /* 0x20 */
} Screen;

extern SharedState D_00206320;
extern void func_00190FE0(int mode);
extern int func_001769E8(void *buffers, int index);
extern void func_001011F8(void);
extern void func_00102DB8(Screen *self);
extern void func_00102F60(Screen *self);
extern void func_00101CB8(Screen *self, void *matrix);
extern void func_00103318(Screen *self, unsigned char level);

static __inline__ unsigned char IsFadingOut(SharedState *state)
{
    return state->fade_out;
}

void func_001029D0(Screen *self, void *matrix)
{
    short fade;

    if (!self->ready)
        return;

    func_00190FE0(0);
    self->buffer ^= 1;
    func_001769E8(self->buffers, self->buffer);
    func_001011F8();
    if (IsFadingOut(&D_00206320)) {
        D_00206320.fade_out = 0;
        self->fade_step = -8;
    }

    fade = self->fade + self->fade_step;
    if (fade > 255)
        fade = 255;
    if (fade < 0)
        fade = 0;
    self->fade = fade;

    if (self->has_model) {
        func_00102DB8(self);
        func_00102F60(self);
    } else {
        func_00101CB8(self, matrix);
    }
    func_00103318(self, fade);
}
