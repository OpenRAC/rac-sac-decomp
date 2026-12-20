/* MU_EvaluateCubic__FP4VEC2PC7Cubic2Df -- 84 bytes. FE.REL 0x0540C0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 8 of 21 words differ.
 * The prologue orders the float-register save and the argument copies
 * differently from retail, and in the second call the move of the parameter
 * into the float argument register is placed in the jump delay slot instead
 * of before the jump. This is an instruction scheduling mismatch around the
 * calls; the call targets and stores match.
 *
 * Evaluates the two cubic curves held in a Cubic2 at parameter t and writes
 * the second evaluation's result into both components of the output vector.
 *
 * Reopen with a form that keeps the parameter in a distinct local or
 * evaluates the second curve through a pointer variable computed earlier,
 * so the argument move is no longer eligible for the delay slot; the
 * compiler flavors already tried did not change this.
 */
typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float v[4];
} VEC4;

typedef struct Cubic2 {
    VEC4 a;     /* +0x00 */
    VEC4 b;     /* +0x10 */
} Cubic2;

extern float MU_EvaluateCubic__FPC4VEC4f(const VEC4 *curve, float t);

void MU_EvaluateCubic__FP4VEC2PC7Cubic2Df(VEC2 *out, const Cubic2 *c, float t)
{
    float r;

    MU_EvaluateCubic__FPC4VEC4f(&c->a, t);
    r = MU_EvaluateCubic__FPC4VEC4f(&c->b, t);
    out->y = r;
    out->x = r;
}
