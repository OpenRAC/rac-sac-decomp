/* func_00144028 -- 300 bytes.
 *
 * A function of the boot executable at 0x00144028; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the frequency of a channel, kept inside the limits of its first voice,
 * and passes it to method 16 of every voice. When the field at 0x88 is set and
 * the frequency went from negative to positive or back, func_001404C8 is called
 * as well.
 * Returns 36 for a channel without a voice, otherwise the first error of the
 * voices or 0.
 */

typedef struct Real Real;
typedef struct Method {
    short delta;
    short index;
    int (*call)(Real *self, float frequency);
} Method;
struct Real {
    char pad_00[0x40];
    float maxFrequency;
    float minFrequency;
    char pad_48[0x4];
    Method *methods;
};
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
    char pad_74[0x14];
    int unk_88;
    char pad_8C[0x44];
    float frequency;
} Channel;
extern int func_001404C8(Channel *self, int search);

int func_00144028(Channel *self, float frequency)
{
    int result = 0;
    float previous = self->frequency;
    int i;
    if (!self->reals[0]) return 36;
    if (frequency < self->reals[0]->minFrequency) frequency = self->reals[0]->minFrequency;
    if (frequency > self->reals[0]->maxFrequency) frequency = self->reals[0]->maxFrequency;
    self->frequency = frequency;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int error = real->methods[16].call((Real *)((char *)real + real->methods[16].delta), self->frequency);
        if (!result) result = error;
    }
    if (self->unk_88) {
        if ((previous < 0.0f && self->frequency > 0.0f) || (previous > 0.0f && self->frequency < 0.0f))
            func_001404C8(self, 1);
    }
    return result;
}
