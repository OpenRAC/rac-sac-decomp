/* func_0016C180 -- 44 bytes.
 *
 * A function of the boot executable at 0x0016C180; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the text D_00202298 into the given buffer with the given limit, using
 * func_00153328. The first two parameters are not used. Returns 0.
 */

extern const char D_00202298[];

extern char *func_00153328(char *to, const char *from, int size);

int func_0016C180(void *self, int index, char *name, int size)
{
    func_00153328(name, D_00202298, size);
    return 0;
}
