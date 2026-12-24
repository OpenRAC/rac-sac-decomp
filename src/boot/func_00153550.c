/* func_00153550 -- 112 bytes.
 *
 * A function of the boot executable at 0x00153550; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares two strings without regard to upper and lower case, at most count
 * characters and at least one. Returns the difference of the last two
 * characters compared.
 */

static __inline__ char Lower(char c)
{
    if ((unsigned int)(c - 65) < 26) c += 32;
    return c;
}

int func_00153550(const char *a, const char *b, int count)
{
    char x, y;
    int i = 0;
    for (;;) {
        x = Lower(*a++);
        y = Lower(*b++);
        i++;
        if (!x) break;
        if (x != y) break;
        if (i >= count) break;
    }
    return x - y;
}
