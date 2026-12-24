/* func_001534F0 -- 96 bytes.
 *
 * A function of the boot executable at 0x001534F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares two strings without regard to the case of the letters A to Z and
 * returns the difference of the first characters that differ, or 0.
 */

static __inline__ char ToLower(char character)
{
    if ((unsigned int)(character - 'A') < 26) character += 'a' - 'A';
    return character;
}

int func_001534F0(const char *a, const char *b)
{
    int x;
    int y;

    do {
        x = ToLower(*a++);
        y = ToLower(*b++);
    } while (x && x == y);
    return x - y;
}
