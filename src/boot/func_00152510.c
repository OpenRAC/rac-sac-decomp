/* func_00152510 -- 48 bytes.
 *
 * A function of the boot executable at 0x00152510; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0014A258 with the section of a lock and marks the lock as entered.
 */

typedef struct Lock {
    void *section;          /* 0x00 */
    int entered;            /* 0x04 */
} Lock;

extern int func_0014A258(void *section);

void func_00152510(Lock *self)
{
    func_0014A258(self->section);
    self->entered = 1;
}
