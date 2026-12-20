/* __negsf2 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Software floating-point negation: unpacks the float, flips its sign and repacks it.
 */

typedef struct {
    int class;
    unsigned int sign;
    int normal_exp;
    unsigned int fraction;
} fp_number_type;

typedef union {
    float value;
} FLO_union_type;

extern void __unpack_f(FLO_union_type *src, fp_number_type *dst);
extern float __pack_f(fp_number_type *src);

float __negsf2(float arg_a)
{
    fp_number_type a;

    __unpack_f((FLO_union_type *)&arg_a, &a);
    a.sign = !a.sign;
    return __pack_f(&a);
}
