/* func_0015BCA8 -- 136 bytes.
 *
 * A function of the boot executable at 0x0015BCA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes two arguments on to the plugin factory of a system, to one of three
 * functions chosen by the kind of plugin (0, 1 or 2), and returns its
 * result. Returns 37 for any other kind.
 */

typedef struct System {
    char pad_000[0x70C];
    void *factory;
} System;

extern int func_0016D7C8(void *factory, int index, unsigned int *handle);
extern int func_0016D828(void *factory, int index, unsigned int *handle);
extern int func_0016D888(void *factory, int index, unsigned int *handle);

int func_0015BCA8(System *self, int kind, int index, unsigned int *handle)
{
    switch (kind) {
    case 1:
        return func_0016D7C8(self->factory, index, handle);
    case 2:
        return func_0016D828(self->factory, index, handle);
    case 0:
        return func_0016D888(self->factory, index, handle);
    }
    return 37;
}
