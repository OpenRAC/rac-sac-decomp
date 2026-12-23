/* MU_EvaluateCubic__FP4VEC2PC7Cubic2Df -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates both cubic polynomials of a Cubic2D at the parameter t.
 */

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Cubic2D {
    VEC4 axis[2];
} Cubic2D;

extern float MU_EvaluateCubic__FPC4VEC4f(const VEC4 *polynomial, float t);

void MU_EvaluateCubic__FP4VEC2PC7Cubic2Df(VEC2 *out, const Cubic2D *poly, float t)
{
    out->x = MU_EvaluateCubic__FPC4VEC4f(&poly->axis[0], t);
    out->y = MU_EvaluateCubic__FPC4VEC4f(&poly->axis[1], t);
}
