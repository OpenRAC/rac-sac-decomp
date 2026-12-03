/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/__cp_exception_info.c
 */

extern char **func_001160A0(void);

char *func_00116FE0(void) {
    return *func_001160A0() + 8;
}
