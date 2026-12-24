/* func_00141C68 -- 408 bytes.
 *
 * A function of the boot executable at 0x00141C68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the position and the velocity of a channel; either may be left out.
 * A value that differs from the stored one sets a flag of the channel. Then
 * every real voice gets its method 27. Returns 36 when the channel has no
 * voice, 48 when bit 4 of the mode of the first voice is clear, else the first
 * error code. The game tests that bit a second time after the copies.
 */

typedef struct Vector {
    float x;
    float y;
    float z;
} Vector;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
    char pad_20[0x2C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    char pad_7C[0xCC];
    Vector position;
    Vector velocity;
} Channel;

int func_00141C68(Channel *self, const Vector *position, const Vector *velocity)
{
    int result = 0;
    int i;
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (position) {
        if (self->position.x != position->x || self->position.y != position->y || self->position.z != position->z) {
            self->flags |= 0x10;
        }
        self->position = *position;
    }
    if (velocity) {
        if (self->velocity.x != velocity->x || self->velocity.y != velocity->y || self->velocity.z != velocity->z) {
            self->flags |= 0x10;
        }
        self->velocity = *velocity;
    }
    if (!(self->reals[0]->mode & 0x10)) return 0;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int error = real->methods[27].call((char *)real + real->methods[27].delta);
        if (!result) result = error;
    }
    return result;
}
