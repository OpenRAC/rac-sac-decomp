/* func_00166C08 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166C08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00165FA0 with it and the other
 * arguments.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;
typedef struct Sound Sound;

extern int func_00165FA0(Codec *self, int index, Sound *sound);

int func_00166C08(PluginState *state, int index, Sound *sound)
{
    return func_00165FA0(state ? (Codec *)((char *)state - 0x1C) : 0, index, sound);
}
