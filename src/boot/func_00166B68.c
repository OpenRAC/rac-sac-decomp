/* func_00166B68 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166B68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00165098 with it.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;

extern int func_00165098(Codec *self);

int func_00166B68(PluginState *state)
{
    return func_00165098(state ? (Codec *)((char *)state - 0x1C) : 0);
}
