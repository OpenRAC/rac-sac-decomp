/* func_0016C500 -- 56 bytes.
 *
 * A function of the boot executable at 0x0016C500; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers the description returned by func_0016B198 with func_0016CEC0,
 * without asking for its number. Returns 0.
 */

extern void *func_0016B198(void);
extern int func_0016CEC0(void *self, void *description, int *id);

int func_0016C500(void *self)
{
    func_0016CEC0(self, func_0016B198(), 0);
    return 0;
}
