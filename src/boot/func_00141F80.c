/* func_00141F80 -- 364 bytes.
 *
 * A function of the boot executable at 0x00141F80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the two given values, each limited to 0 to 1, at 0x198 and 0x19C of a
 * channel, then limits the pair at 0x188 and 0x18C in the same way and passes
 * it to method 29 of every voice. func_0013EC58 lowers two levels of the
 * channel by one value of each pair. Returns 36 when the channel has no voice,
 * 48 when its first voice lacks mode bit 0x10, otherwise the result of
 * func_0013EC58. The original code tests the mode bit a second time before it
 * applies the second pair.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, float direct, float second);
} Method;
typedef struct Real {
    char pad_00[0x1C];
    int mode;
    char pad_20[0x2C];
    Method *methods;
} Real;
typedef struct Channel {
    char pad_000[0x30];
    int realCount;
    Real *reals[16];
    char pad_074[0x114];
    float direct;       /* 0x188 */
    float second;       /* 0x18C */
    char pad_190[8];
    float userDirect;   /* 0x198 */
    float userSecond;   /* 0x19C */
} Channel;

extern int func_0013EC58(Channel *self);

static __inline__ int ApplyValues(Channel *self, float direct, float second)
{
    int i;
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (direct < 0.0f) direct = 0.0f;
    if (second < 0.0f) second = 0.0f;
    if (direct > 1.0f) direct = 1.0f;
    if (second > 1.0f) second = 1.0f;
    self->direct = direct;
    self->second = second;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        real->methods[29].call((char *)real + real->methods[29].delta, direct, second);
    }
    return func_0013EC58(self);
}

int func_00141F80(Channel *self, float direct, float second)
{
    if (!self->reals[0]) return 36;
    if (!(self->reals[0]->mode & 0x10)) return 48;
    if (direct < 0.0f) direct = 0.0f;
    if (second < 0.0f) second = 0.0f;
    if (direct > 1.0f) direct = 1.0f;
    if (second > 1.0f) second = 1.0f;
    self->userDirect = direct;
    self->userSecond = second;
    return ApplyValues(self, self->direct, self->second);
}
