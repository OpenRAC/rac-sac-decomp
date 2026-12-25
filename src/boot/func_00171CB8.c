/* func_00171CB8 -- 612 bytes.
 *
 * Changes the table of speaker levels of one input of a channel into a volume
 * and a position. The volume is the root of the sum of the squares of the
 * levels, without the centre and the low frequency speaker, limited to 1 and
 * multiplied by the volume given. The left and right levels and the front and
 * back levels give a direction in two numbers from -1 to 1. Both are passed to
 * the voice. Does nothing without a table. Always returns 0.
 */

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)(void *self, float side, float depth);
} VirtualEntry;

typedef struct System {
    char pad_000[0x504];
    int inputCount;                     /* 0x504 */
    int outputCount;                    /* 0x508 */
    char pad_50C[0x478];
    int speakerMode;                    /* 0x984 */
} System;

typedef struct Channel {
    char pad_000[0x138];
    float *levels;                      /* 0x138 */
} Channel;

typedef struct Voice {
    System *system;                     /* 0x00 */
    int input;                          /* 0x04 */
    int unk_08;
    Channel *channel;                   /* 0x0C */
    char pad_10[0x3C];
    VirtualEntry *methods;              /* 0x4C */
} Voice;

extern float sqrtf(float value);

#define LEVEL(i) __builtin_fabsf(self->channel->levels[(i) * self->system->inputCount + self->input])
#define CLAMP(x) ((x) < -1.0f ? -1.0f : (x) > 1.0f ? 1.0f : (x))

int func_00171CB8(Voice *self, float volume)
{
    if (self->channel && self->channel->levels) {
        float side;
        float depth;
        float sum;
        int count;
        int i;
        float total;
        VirtualEntry *entry;

        side = 0.0f;
        count = self->system->outputCount;
        if (self->system->speakerMode == 7) count = 6;
        depth = side;
        sum = side;

        for (i = 0; i < count; i++) {
            float level;

            if (i == 2 || i == 3) continue;
            level = LEVEL(i);
            sum += level * level;
        }
        sum = sqrtf(sum);
        for (i = 0; i < count; i++) {
            float level = LEVEL(i) / sum;

            if (i == 0 || i == 4 || i == 6) {
                side -= level;
            } else if (i == 1 || i == 5 || i == 7) {
                side += level;
            }
            if (i == 0 || i == 1) {
                depth += level;
            } else if (i == 4 || i == 5) {
                depth -= level;
            }
        }
        total = sum > 1.0f ? 1.0f : sum;
        total *= volume;
        ((int (*)(void *, float))self->methods[15].function)((char *)self + self->methods[15].delta, total);
        entry = &self->methods[17];
        entry->function((char *)self + entry->delta, CLAMP(side), CLAMP(depth));
    }
    return 0;
}
