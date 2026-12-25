/* func_00189B60 -- 156 bytes.
 *
 * Writes an integer as text in the given base, from a table of digits. In base
 * ten a negative value gets its magnitude, and a minus sign is added for a
 * negative value. The digits are made in reverse and then turned around.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/itoa.c.
 */

extern const char D_001CFC50[];         /* the digits */
extern char *func_00189AE8(char *text);

char *func_00189B60(int value, char *text, int base)
{
    int negative;
    int length;
    unsigned int rest = value;

    negative = value < 0;
    if (negative) {
        if (base == 10) {
            rest = -value;
        }
    }
    length = 0;
    do {
        text[length++] = D_001CFC50[rest % base];
        rest = rest / base;
    } while (rest != 0);
    if (negative) {
        text[length++] = '-';
    }
    text[length] = 0;
    return func_00189AE8(text);
}
