/* modff -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a float into its integer part, stored through the pointer, and its
 * fraction, which is returned with the sign of the argument.
 */

typedef union FloatWord {
    float value;
    int word;
} FloatWord;

#define GET_FLOAT_WORD(i, d)            \
    do {                                \
        FloatWord u;                    \
        u.value = (d);                  \
        (i) = u.word;                   \
    } while (0)

#define SET_FLOAT_WORD(d, i)            \
    do {                                \
        FloatWord u;                    \
        u.word = (i);                   \
        (d) = u.value;                  \
    } while (0)

float modff(float x, float *iptr)
{
    int i0;
    int j0;
    unsigned int i;

    GET_FLOAT_WORD(i0, x);
    j0 = ((i0 >> 23) & 0xFF) - 0x7F;            /* exponent of x */
    if (j0 < 23) {
        if (j0 < 0) {                           /* |x| < 1 */
            SET_FLOAT_WORD(*iptr, i0 & 0x80000000);
            return x;
        } else {
            i = 0x007FFFFF >> j0;
            if ((i0 & i) == 0) {                /* x is integral */
                unsigned int ix;

                *iptr = x;
                GET_FLOAT_WORD(ix, x);
                SET_FLOAT_WORD(x, ix & 0x80000000);
                return x;
            } else {
                SET_FLOAT_WORD(*iptr, i0 & ~i);
                return x - *iptr;
            }
        }
    } else {                                    /* no fraction part */
        unsigned int ix;

        *iptr = x;
        GET_FLOAT_WORD(ix, x);
        SET_FLOAT_WORD(x, ix & 0x80000000);
        return x;
    }
}
