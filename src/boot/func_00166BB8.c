/* func_00166BB8 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166BB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00165B28 with it and the other
 * arguments.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;

extern int func_00165B28(Codec *self, int index, unsigned int position, int unit);

int func_00166BB8(PluginState *state, int index, unsigned int position, int unit)
{
    return func_00165B28(state ? (Codec *)((char *)state - 0x1C) : 0, index, position, unit);
}
