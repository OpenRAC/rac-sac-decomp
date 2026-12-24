/* __fpcmp_parts_f -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares two unpacked single-precision numbers (class, sign, exponent,
 * fraction) and returns -1, 0 or 1; an operand that is not a number gives 1.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/__fpcmp_parts_d.c.
 */

typedef struct FpNumber {
    unsigned int kind;          /* 0x00: 0 and 1 = not a number, 2 = zero, 3 = number, 4 = infinity */
    int sign;                   /* 0x04 */
    int exponent;               /* 0x08 */
    unsigned int fraction;      /* 0x0C */
} FpNumber;

static __inline__ int IsNan(const FpNumber *x)
{
    return x->kind == 0 || x->kind == 1;
}

static __inline__ int IsInfinity(const FpNumber *x)
{
    return x->kind == 4;
}

static __inline__ int IsZero(const FpNumber *x)
{
    return x->kind == 2;
}

int __fpcmp_parts_f(FpNumber *a, FpNumber *b)
{
    if (IsNan(a) || IsNan(b)) {
        return 1;
    }
    if (IsInfinity(a)) {
        if (IsInfinity(b)) {
            return b->sign - a->sign;
        }
        return a->sign ? -1 : 1;
    }
    if (IsInfinity(b)) {
        return b->sign ? 1 : -1;
    }
    if (IsZero(a)) {
        if (IsZero(b)) {
            return 0;
        }
        if (b->sign) {
            return 1;
        }
        return -1;
    }
    if (IsZero(b)) {
        return a->sign ? -1 : 1;
    }
    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }
    if (a->exponent > b->exponent) {
        return a->sign ? -1 : 1;
    }
    if (a->exponent < b->exponent) {
        return a->sign ? 1 : -1;
    }
    if (a->fraction > b->fraction) {
        return a->sign ? -1 : 1;
    }
    if (a->fraction < b->fraction) {
        return a->sign ? 1 : -1;
    }
    return 0;
}
