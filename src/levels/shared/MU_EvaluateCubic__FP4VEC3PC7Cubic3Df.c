/* MU_EvaluateCubic__FP4VEC3PC7Cubic3Df -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates the three cubic polynomials of a Cubic3Df at the parameter t
 * and writes the three results to the VEC3 output.
 */

struct VEC3 {
    float x, y, z;
};

struct Cubic {
    float cubic, quadratic, linear, constant;
};

struct Cubic3Df {
    struct Cubic axis[3];
};

extern float MU_EvaluateCubic__FPC4VEC4f(const struct Cubic *polynomial, float t);

void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(struct VEC3 *out, const struct Cubic3Df *poly, float t)
{
    out->x = MU_EvaluateCubic__FPC4VEC4f(&poly->axis[0], t);
    out->y = MU_EvaluateCubic__FPC4VEC4f(&poly->axis[1], t);
    out->z = MU_EvaluateCubic__FPC4VEC4f(&poly->axis[2], t);
}
