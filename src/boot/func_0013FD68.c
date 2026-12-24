/* func_0013FD68 -- 360 bytes.
 *
 * A function of the boot executable at 0x0013FD68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a channel on the object passed as the second argument, which goes to
 * func_001401C8. Returns 36 when the channel has no voice, or the error code
 * of a step that fails. Pauses the channel, sets its two levels to 0.0 or 1.0,
 * applies the settings when it is reset, and starts the voices. The channel
 * is resumed at the end unless it is to stay paused.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct System {
    char pad_000[0x528];
    Vector unk_528;
} System;

typedef struct Channel {
    char pad_000[0x2C];
    System *system;     /* 0x02C */
    int realCount;      /* 0x030 */
    void *reals[16];    /* 0x034 */
    char pad_074[0x2C];
    float unk_0A0;
    float unk_0A4;
} Channel;

extern int func_001401C8(Channel *channel, void *a1, int reset);
extern int func_00140E58(Channel *channel, int paused);
extern int func_0013E8E8(Channel *channel);
extern int func_00142690(Channel *channel, int a1, int a2);
extern int func_001403E0(Channel *channel);
extern int func_001452C0(Channel *channel, unsigned int *mode);
extern void *func_001848AC(void *dst, int value, unsigned int size);
extern int func_00141C68(Channel *channel, Vector *position, Vector *velocity);

int func_0013FD68(Channel *self, void *a1, int paused, int reset, int silent)
{
    int result;
    if (!self->reals[0]) return 36;
    result = func_001401C8(self, a1, reset);
    if (result) return result;
    result = func_00140E58(self, 1);
    if (result) return result;
    if (silent) {
        self->unk_0A0 = 0.0f;
        self->unk_0A4 = 0.0f;
    } else {
        self->unk_0A0 = 1.0f;
        self->unk_0A4 = 1.0f;
    }
    if (reset) {
        result = func_0013E8E8(self);
        if (result) return result;
        result = func_00142690(self, 0, 2);
        if (result) return result;
    }
    result = func_001403E0(self);
    if (result) return result;
    if (reset) {
        Vector velocity;
        unsigned int mode = 0;
        func_001452C0(self, &mode);
        if (mode & 0x10) {
            func_001848AC(&velocity, 0, sizeof(velocity));
            result = func_00141C68(self, &self->system->unk_528, &velocity);
            if (result) return result;
        }
    }
    if (!paused) {
        result = func_00140E58(self, 0);
        if (result) return result;
    }
    return 0;
}
