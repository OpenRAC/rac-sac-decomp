/* SCUS_976.23 0x00189868, prodg2952+gnu-as:-O2 -G0.
 * First differing byte at 0x0018986E (124 bytes linked).
 * The Size Matters source uses ProDG 2.95.3. Retry with that pinned
 * compiler before altering the source to compensate for code generation.
 */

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
