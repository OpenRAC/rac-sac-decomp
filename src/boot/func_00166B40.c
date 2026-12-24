/* func_00166B40 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166B40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00164118 with it and the other
 * arguments.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;

extern int func_00164118(Codec *self, unsigned int mode, void *info);

int func_00166B40(PluginState *state, unsigned int mode, void *info)
{
    return func_00164118(state ? (Codec *)((char *)state - 0x1C) : 0, mode, info);
}
