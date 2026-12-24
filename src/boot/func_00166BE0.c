/* func_00166BE0 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166BE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00165E88 with it and the other
 * arguments.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;

extern int func_00165E88(Codec *self, unsigned int *position, int unit);

int func_00166BE0(PluginState *state, unsigned int *position, int unit)
{
    return func_00165E88(state ? (Codec *)((char *)state - 0x1C) : 0, position, unit);
}
