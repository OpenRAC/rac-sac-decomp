/* MOBY_GetCollisionCenter__FP4VEC3PC4Moby -- 124 bytes. LEVEL1.REL 0x05C960 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: code-generation steering (dummy copy and widened type)::
 * `int found; long long ok; found = MOBY_GetCollisionAABB...() != 0; ok =
 * found; if (ok) {...}` -- a long long copy of a bool only there to keep
 * the compiler from folding the test. Without it: LEVEL1.REL 0x05C960 DIFF
 * 124: first difference at body byte 0x20, 22 word(s) differ; object.text
 * is 120 bytes, the body is 124 (retail has `sltu $v0,$zero,$v0` before the
 * beqz; the clean form compiles to a plain beqz).
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0824E8.c (commit 3470a58cb).
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(float *first, float *second, void *source);

void MOBY_GetCollisionCenter__FP4VEC3PC4Moby(float *out, void *source)
{
    float first[4];
    float second[4];
    int found;
    long long ok;

    found = MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(first, second, source) != 0;
    ok = found;
    if (ok) {
        out[0] = (first[0] + second[0]) * 0.5f;
        out[1] = (first[1] + second[1]) * 0.5f;
        out[2] = (first[2] + second[2]) * 0.5f;
    }
}
