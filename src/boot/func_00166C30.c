/* func_00166C30 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166C30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00166290 with it and the other
 * arguments.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;
typedef struct Description Description;

extern int func_00166290(Codec *self, int index, Description *description);

int func_00166C30(PluginState *state, int index, Description *description)
{
    return func_00166290(state ? (Codec *)((char *)state - 0x1C) : 0, index, description);
}
