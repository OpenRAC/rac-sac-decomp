/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/__throw_type_match.c
 */

extern int func_00184C34(const char *a, const char *b);

void *func_00115FE8(const char *thrown, const char *caught, void *ptr) {
    void *result = ptr;
    if (func_00184C34(thrown, caught) != 0)
        result = 0;
    return result;
}
