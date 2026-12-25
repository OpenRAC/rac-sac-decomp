/* func_00189C00 -- 1468 bytes.
 *
 * A function of the boot executable at 0x00189C00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a double to decimal text in a static buffer and returns that
 * buffer. The arguments give the number of decimals, the conversion letter,
 * whether trailing zeros are removed, and an optional place for a minus
 * sign. With the letter f the text is in fixed notation, with any other
 * letter it has one digit, a point, the decimals, the letter and a signed
 * exponent of at least two digits. Infinite and invalid values give the
 * texts Inf, -Inf and NaN.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/fftoa.c.
 */
typedef union {
    double value;
    struct {
        int low;
        int high;
    } words;
} DoubleWords;

extern char D_0028EE98[] __attribute__((aligned(8)));

extern char *strcpy(char *destination, const char *source);
extern double func_0018E0F8(double value);
extern double func_0018E2E8(double dividend, double divisor);
extern int func_00189A78(char *digits, int length);
extern char *func_00189B60(int value, char *buffer, int radix);

/* Puts a double into the union and reads its low word. */
#define GET_LOW_WORD(split, low_word, number) \
    do {                                    \
        (split).value = (number);           \
        (low_word) = (split).words.low;     \
    } while (0)

/* Splits off the last digit of a whole number; the text takes at most 163 of them. */
#define TAKE_DIGIT(number)                  \
    do {                                    \
        if (count >= 163)                   \
            goto reverse;                   \
        digit = func_0018E2E8(number, 10.0);  \
    } while (0)

/* Writes the last digit of a whole number as the next character. */
#define PUT_DIGIT(number)                   \
    do {                                    \
        char letter;                        \
                                            \
        TAKE_DIGIT(number);                 \
        letter = digit + '0';               \
        digits[count] = letter;             \
    } while (0)

char *func_00189C00(double value, int precision, char conversion, int trim, char *sign)
{
    DoubleWords split;
    int sign_bit;
    int low;
    int mantissa;
    int exponent;
    int count;
    int point;
    int decimals;
    int last;
    int digit;
    int i;
    double epsilon;
    char *digits;

    GET_LOW_WORD(split, low, value);
    sign_bit = ((unsigned int)split.words.high >> 20) & 0x800;
    exponent = ((unsigned int)split.words.high >> 20) & 0x7FF;
    mantissa = split.words.high & 0xFFFFF;
    if (exponent == 0x7FF) {
        if (mantissa == 0 && low == 0) {
            if (sign_bit)
                strcpy(D_0028EE98, "-Inf");
            else
                strcpy(D_0028EE98, "Inf");
        } else {
            strcpy(D_0028EE98, "NaN");
        }
        return D_0028EE98;
    }

    decimals = precision;
    count = 0;
    if (value < 0.0) {
        if (sign) {
            *sign = '-';
            digits = D_0028EE98;
        } else {
            D_0028EE98[0] = '-';
            digits = D_0028EE98 + 1;
        }
        value = 0.0 - value;
    } else {
        digits = D_0028EE98;
    }

    if (value >= 1.0) {
        double integer = func_0018E0F8(value);

        value = value - integer;
        do {
            PUT_DIGIT(integer);
            integer -= digit;
            count++;
            integer *= 0.1;
        } while (integer >= 1.0);
    reverse:
        for (digit = 0, i = count - 1; digit < i; digit++, i--) {
            char saved = digits[digit];
            digits[digit] = digits[i];
            digits[i] = saved;
        }
    }

    point = count;
    if (point == 0) {
        if (conversion != 'f') {
            if (value != 0.0) {
                while ((value *= 10.0) < 1.0 && point >= -1020)
                    point--;
                point--;
            }
            if (value >= 1.0) {
                value *= 0.1;
                decimals++;
            }
        } else {
            digits[0] = '0';
            count = 1;
        }
    }

    if (point < 0)
        last = decimals;
    else if (conversion == 'f')
        last = decimals + (point > 0 ? point : 1);
    else
        last = decimals + 1;

    epsilon = 5.5511151231257827e-17;
    for (;;) {
        value *= 10.0;
        digit = value;
        value -= digit;
        epsilon *= 10.0;
        if (count < last && value >= epsilon && value <= 1.0 - epsilon)
            digits[count++] = digit + '0';
        else
            break;
    }
    if (value >= 0.5)
        digit++;
    digits[count++] = digit + '0';
    while (count <= last)
        digits[count++] = '0';

    if (!func_00189A78(digits, last + 1)) {
        digits[0] = '1';
        last++;
        point++;
    }

    if (precision != 0) {
        int dot = 1;

        if (conversion == 'f' && point >= 1)
            dot = point;
        for (count = last; count > dot; count--)
            digits[count] = digits[count - 1];
        digits[dot] = '.';
    } else {
        last--;
    }

    if (trim) {
        while (last != 0 && digits[last] == '0')
            last--;
        if (digits[last] == '.')
            last--;
    }

    if (conversion != 'f') {
        digits[++last] = conversion;
        if (point >= 0) {
            if (point != 0)
                point--;
            digits[++last] = '+';
            if (point < 10)
                digits[++last] = '0';
        } else {
            digits[++last] = '-';
            if (point > -10)
                digits[++last] = '0';
            point = -point;
        }
        last++;
        func_00189B60(point, digits + last, 10);
    } else {
        digits[last + 1] = 0;
    }
    return D_0028EE98;
}
