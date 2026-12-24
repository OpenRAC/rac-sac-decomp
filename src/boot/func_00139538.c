/* func_00139538 -- 292 bytes.
 *
 * A function of the boot executable at 0x00139538; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the software mixing format of the system of a handle. Stores the
 * output rate, the sample format, the numbers of output channels and input
 * channels, the resampling method and the number of bits of a sample, each
 * only when a place for it is given. Returns the error code when the handle is
 * not valid, otherwise 0.
 */

typedef struct System {
    char pad_000[0x4F8];
    int format;             /* 0x4F8 */
    int rate;               /* 0x4FC */
    char pad_500[4];
    int inputChannels;      /* 0x504 */
    int outputChannels;     /* 0x508 */
    char pad_50C[0x43C];
    int resampleMethod;     /* 0x948 */
} System;

extern int func_0015B460(void *handle, System **out);

static __inline__ int GetFormat(System *system, int *rate, int *format, int *outputChannels,
                                int *inputChannels, int *resampleMethod, int *bits)
{
    if (rate) *rate = system->rate;
    if (format) *format = system->format;
    if (outputChannels) *outputChannels = system->outputChannels;
    if (inputChannels) *inputChannels = system->inputChannels;
    if (resampleMethod) *resampleMethod = system->resampleMethod;
    if (bits) {
        switch (system->format) {
        case 1:
            *bits = 8;
            break;
        case 2:
            *bits = 16;
            break;
        case 3:
            *bits = 24;
            break;
        case 4:
        case 5:
            *bits = 32;
            break;
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            *bits = 0;
            break;
        }
    }
    return 0;
}

int func_00139538(void *handle, int *rate, int *format, int *outputChannels,
                  int *inputChannels, int *resampleMethod, int *bits)
{
    System *system;
    int result = func_0015B460(handle, &system);
    if (result) return result;
    return GetFormat(system, rate, format, outputChannels, inputChannels, resampleMethod, bits);
}
