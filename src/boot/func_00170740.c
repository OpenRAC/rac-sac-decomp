/* func_00170740 -- 112 bytes.
 *
 * A function of the boot executable at 0x00170740; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares two strings of 16-bit characters without regard to the case of the
 * letters A to Z. Stops at a difference, at the end mark or after count
 * characters; at least one character is always compared. Returns the
 * difference of the last two characters.
 */

static __inline__ short ToLower(short character)
{
    if ((unsigned int)(character - 'A') < 26)
        character += 'a' - 'A';
    return character;
}

int func_00170740(const short *a, const short *b, int count)
{
    short left, right;
    int i = 0;

    do {
        left = ToLower(*a++);
        right = ToLower(*b++);
        i++;
        if (!left)
            break;
    } while (left == right && i < count);
    return left - right;
}
