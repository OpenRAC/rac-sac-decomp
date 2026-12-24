/* func_0016F810 -- 72 bytes.
 *
 * A function of the boot executable at 0x0016F810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds 16 bytes of kind 9 to a table of memory use, then lets func_00151E08
 * add the rest of the object and returns its result.
 */

typedef struct Stream Stream;

extern void func_001494C8(int *usage, int kind, int size);
extern int func_00151E08(Stream *self, int *usage);

int func_0016F810(Stream *self, int *usage)
{
    func_001494C8(usage, 9, 16);
    return func_00151E08(self, usage);
}
