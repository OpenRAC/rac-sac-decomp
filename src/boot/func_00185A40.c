/* func_00185A40 -- 32 bytes.
 *
 * A function of the boot executable at 0x00185A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs func_001855E0 on every open stream of a reentrancy record.
 * func_001858A0 installs it as the cleanup hook of the record.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/GLOBALWAD_FindSound__FUi.c,
 * another function with the same instructions.
 */

struct _FILE;
struct _reent;

extern int func_00186130(struct _reent *ptr, int (*function)(struct _FILE *));
extern int func_001855E0(struct _FILE *fp);

void func_00185A40(struct _reent *ptr) {
    func_00186130(ptr, func_001855E0);
}
