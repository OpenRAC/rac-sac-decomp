/* fptodp -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/FRONTEND_024140.c (commit 3470a58cb).
 */

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    unsigned int fraction;
} fp_number_type;

void __unpack_f(float *, fp_number_type *);
double __make_dp(fp_class_type, unsigned int, int, unsigned long long);

double fptodp(float value)
{
    fp_number_type out;
    __unpack_f(&value, &out);
    return __make_dp(out.class, out.sign, out.normal_exp, (unsigned long long)out.fraction << 30);
}
