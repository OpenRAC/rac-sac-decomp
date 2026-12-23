/* func_FE_06A008 -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds two unpacked soft-float numbers with a 32-bit fraction and returns the
 * result record.
 *
 * Adapted from rac-sac-decomp src/levels/shared/func_FE_069340.c.
 */

typedef enum {
    CLASS_SNAN = 0,
    CLASS_QNAN = 1,
    CLASS_ZERO = 2,
    CLASS_NUMBER = 3,
    CLASS_INFINITY = 4
} Cls;

typedef struct {
    Cls cls;
    unsigned int sign;
    int exp;
    union {
        unsigned int l;
    } fraction;
} Fp;

extern Fp D_FE_002251C0;

static inline int isnan(Fp *x)
{
    return x->cls == CLASS_SNAN || x->cls == CLASS_QNAN;
}

static inline int isinf(Fp *x)
{
    return x->cls == CLASS_INFINITY;
}

static inline int iszero(Fp *x)
{
    return x->cls == CLASS_ZERO;
}

Fp *func_FE_06A008(Fp *a, Fp *b, Fp *tmp)
{
    int tfraction;
    int a_normal_exp;
    int b_normal_exp;
    unsigned int a_fraction;
    unsigned int b_fraction;

    if (isnan(a))
        return a;
    if (isnan(b))
        return b;
    if (isinf(a)) {
        if (isinf(b) && a->sign != b->sign)
            return &D_FE_002251C0;
        return a;
    }
    if (isinf(b))
        return b;
    if (iszero(b)) {
        if (iszero(a)) {
            *tmp = *a;
            tmp->sign = a->sign & b->sign;
            return tmp;
        }
        return a;
    }
    if (iszero(a))
        return b;

    {
        int diff;
        a_normal_exp = a->exp;
        b_normal_exp = b->exp;
        a_fraction = a->fraction.l;
        b_fraction = b->fraction.l;
        diff = a_normal_exp - b_normal_exp;
        if (diff < 0)
            diff = -diff;
        if (diff < 32) {
            while (a_normal_exp > b_normal_exp) {
                b_normal_exp++;
                b_fraction = (b_fraction & 1) | (b_fraction >> 1);
            }
            while (b_normal_exp > a_normal_exp) {
                a_normal_exp++;
                a_fraction = (a_fraction & 1) | (a_fraction >> 1);
            }
        } else {
            if (a_normal_exp > b_normal_exp) {
                b_normal_exp = a_normal_exp;
                b_fraction = 0;
            } else {
                a_normal_exp = b_normal_exp;
                a_fraction = 0;
            }
        }
    }
    if (a->sign != b->sign) {
        if (a->sign) {
            tfraction = -a_fraction + b_fraction;
        } else {
            tfraction = a_fraction - b_fraction;
        }
        if (tfraction >= 0) {
            tmp->sign = 0;
            tmp->exp = a_normal_exp;
            tmp->fraction.l = tfraction;
        } else {
            tmp->sign = 1;
            tmp->exp = a_normal_exp;
            tmp->fraction.l = -tfraction;
        }
        while (tmp->fraction.l < 0x40000000U && tmp->fraction.l) {
            tmp->fraction.l <<= 1;
            tmp->exp--;
        }
    } else {
        tmp->sign = a->sign;
        tmp->exp = a_normal_exp;
        tmp->fraction.l = a_fraction + b_fraction;
    }
    tmp->cls = CLASS_NUMBER;
    if (tmp->fraction.l >= 0x80000000U) {
        tmp->fraction.l = (tmp->fraction.l & 1) | (tmp->fraction.l >> 1);
        tmp->exp++;
    }
    return tmp;
}
