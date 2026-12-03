/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/uncaught_exception__Fv.c
 */

struct cp_eh_info {
    char pad0[0x14];
    int handler_active;
};

extern struct cp_eh_info **func_001160A0(void);

int func_00117558(void) {
    struct cp_eh_info *info = *func_001160A0();
    int result = 0;
    if (info)
        result = !info->handler_active;
    return result;
}
