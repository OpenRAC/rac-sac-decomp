/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/strncasecmp.c
 */

/* func_001898E8, retail 0x01ECA480: like strcasecmp but stops after n characters. */
extern int func_0018DDB0(int c);
int func_001898E8(const char *a, const char *b, unsigned int n)
{
    if (n == 0) return 0;
    for (;;) {
        if (--n == (unsigned int)-1) break;
        if (func_0018DDB0(*a) != func_0018DDB0(*b)) break;
        if (n == 0) break;
        if (*a == 0) break;
        if (*b == 0) break;
        a++;
        b++;
    }
    return func_0018DDB0((unsigned char)*a) - func_0018DDB0((unsigned char)*b);
}
