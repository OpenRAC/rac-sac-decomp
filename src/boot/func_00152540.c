/* func_00152540 -- 44 bytes.
 *
 * A function of the boot executable at 0x00152540; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0014A2C0 with the section of a lock and clears its entered mark.
 */

typedef struct Lock {
    void *section;          /* 0x00 */
    int entered;            /* 0x04 */
} Lock;

extern int func_0014A2C0(void *section);

void func_00152540(Lock *self)
{
    func_0014A2C0(self->section);
    self->entered = 0;
}
