/* func_00166B90 -- 36 bytes.
 *
 * A function of the boot executable at 0x00166B90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the address of the part at 0x1C into the address of the whole object, a
 * null pointer staying null, and calls func_00165318 with it and the other
 * arguments.
 */

typedef struct PluginState PluginState;
typedef struct Codec Codec;

extern int func_00165318(Codec *self, void *buffer, unsigned int length, unsigned int *read);

int func_00166B90(PluginState *state, void *buffer, unsigned int length, unsigned int *read)
{
    return func_00165318(state ? (Codec *)((char *)state - 0x1C) : 0, buffer, length, read);
}
