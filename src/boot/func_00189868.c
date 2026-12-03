/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/strcasecmp.c
 */

/* func_00189868, retail 0x01ECA400: compares case-insensitively through func_0018DDB0 until the first difference or the end of the first string. */
extern int func_0018DDB0(int c);
int func_00189868(const char *a, const char *b)
{
    while (*a != 0) {
        if (func_0018DDB0(*a) != func_0018DDB0(*b)) break;
        a++;
        b++;
    }
    return func_0018DDB0((unsigned char)*a) - func_0018DDB0((unsigned char)*b);
}
