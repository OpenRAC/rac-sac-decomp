/* func_001706E0 -- 96 bytes.
 *
 * A function of the boot executable at 0x001706E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares two strings of 16-bit characters without regard to the case of the
 * letters A to Z and returns the difference of the first characters that
 * differ, or 0.
 */

static __inline__ short ToLower(short character)
{
    if ((unsigned int)(character - 'A') < 26) {
        character += 'a' - 'A';
    }
    return character;
}

int func_001706E0(const short *a, const short *b)
{
    short first, second;

    for (;;) {
        first = ToLower(*a++);
        second = ToLower(*b++);
        if (!first) {
            break;
        }
        if (first != second) {
            break;
        }
    }
    return first - second;
}
