/* func_00166C68 -- 112 bytes.
 *
 * A function of the boot executable at 0x00166C68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the memory of the object that contains the given part. With a tracker
 * the count is made only once, and the field at 0x104 remembers that; without
 * one the field is cleared again. Returns the error of func_001668B0, else 0.
 */

typedef struct PluginState PluginState;

typedef struct Codec {
    char pad_00[0x104];
    int counted;                /* 0x104 */
} Codec;

extern int func_001668B0(Codec *self, int *tracker);

int func_00166C68(PluginState *state, int *tracker)
{
    Codec *self = state ? (Codec *)((char *)state - 0x1C) : 0;
    int result;

    if (tracker) {
        if (!self->counted) {
            result = func_001668B0(self, tracker);
            if (result) return result;
            self->counted = 1;
        }
    } else {
        result = func_001668B0(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}
