/* func_001444B8 -- 196 bytes.
 *
 * A function of the boot executable at 0x001444B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the float at 0xC8 of a channel, kept between 0 and 1, and passes it to
 * method 26 of its voices, as long as the method returns something other than
 * 0. Returns 36 for a channel without a voice, otherwise 0.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(Real *self, float value);
} Method;
struct Real {
    char pad_00[0x4C];
    Method *methods;
};
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    char pad_74[0x54];
    float unk_C8;
} Channel;

int func_001444B8(Channel *self, float value)
{
    int i;
    if (!self->reals[0]) return 36;
    if (value < 0.0f) value = 0.0f;
    if (value > 1.0f) value = 1.0f;
    self->unk_C8 = value;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        if (!real->methods[26].call((Real *)((char *)real + real->methods[26].delta), value)) return 0;
    }
    return 0;
}
