/* func_00185A60 -- 36 bytes.
 *
 * A function of the boot executable at 0x00185A60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs the stream cleanup of func_00185A40 on the default reentrancy record.
 */

struct _reent;

extern struct _reent *D_001CF8E4;
extern void func_00185A40(struct _reent *ptr);

void func_00185A60(void)
{
    func_00185A40(D_001CF8E4);
}
