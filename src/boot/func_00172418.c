/* func_00172418 -- 488 bytes.
 *
 * A function of the boot executable at 0x00172418; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Applies a set of mode bits to the mode word at +0x1C. Bits of one group
 * exclude each other: the lowest three, 0x40000 and 0x80000, then
 * 0x100000, 0x200000 and 0x4000000, then 8 and 0x10. Bits 0x40000000 and
 * 0x80000000 are copied. Setting bit 8 also resets five values of the
 * attached channel; without a channel the function stops before that.
 * Returns 0. The original tests the lowest three bits together first, then each
 * one.
 */

struct Channel {
    char pad_000[0x13C];
    float field_13C;
    float field_140;
    float field_144;
    char pad_148[0x24];
    float field_16C;
    char pad_170[0x18];
    float field_188;
};

struct Object {
    char pad_00[0xC];
    struct Channel *channel;    /* 0x0C */
    char pad_10[0xC];
    unsigned int mode;          /* 0x1C */
};

int func_00172418(struct Object *self, unsigned int mode)
{
    if (mode & 7) {
        self->mode &= ~7;
        if (mode & 1)
            self->mode |= 1;
        else if (mode & 2)
            self->mode |= 2;
        else if (mode & 4)
            self->mode |= 4;
    }

    if (mode & 0x40000) {
        self->mode &= ~0x80000;
        self->mode |= 0x40000;
    } else if (mode & 0x80000) {
        self->mode &= ~0x40000;
        self->mode |= 0x80000;
    }

    if (mode & 0x100000) {
        self->mode &= ~0x200000;
        self->mode &= ~0x4000000;
        self->mode |= 0x100000;
    } else if (mode & 0x200000) {
        self->mode &= ~0x100000;
        self->mode &= ~0x4000000;
        self->mode |= 0x200000;
    } else if (mode & 0x4000000) {
        self->mode &= ~0x100000;
        self->mode &= ~0x200000;
        self->mode |= 0x4000000;
    }

    if (mode & 0x40000000)
        self->mode |= 0x40000000;
    else
        self->mode &= ~0x40000000;

    if (mode & 0x80000000)
        self->mode |= 0x80000000;
    else
        self->mode &= ~0x80000000;

    if (mode & 8) {
        if (self->channel == 0)
            return 0;
        self->mode &= ~0x10;
        self->mode |= 8;
        self->channel->field_140 = 1.0f;
        self->channel->field_188 = 0.0f;
        self->channel->field_13C = 1.0f;
        self->channel->field_16C = 1.0f;
        self->channel->field_144 = 1.0f;
    } else if (mode & 0x10) {
        self->mode &= ~8;
        self->mode |= 0x10;
    }
    return 0;
}
