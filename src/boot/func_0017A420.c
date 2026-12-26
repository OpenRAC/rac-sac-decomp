/* func_0017A420 -- 140 bytes.
 *
 * Mixes the first three components of two vectors: those of the first with the weight,
 * those of the second with one minus the weight. The last component comes from the
 * first vector.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* weight * a + (1 - weight) * b in the first three components; the last one of a. */
static __inline__ void EeVu0InterVectorXYZ(Vector *result, const Vector *a, const Vector *b, float weight)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\t"
        "mfc1 $8,%3\n\t"
        "qmtc2.ni $8,$vf6\n\t"
        "vmove.w $vf9,$vf4\n\t"
        "vaddw.x $vf7,$vf0,$vf0w\n\t"
        "vsub.x $vf8,$vf7,$vf6\n\t"
        "vmulax.xyz ACC,$vf4,$vf6x\n\t"
        "vmaddx.xyz $vf9,$vf5,$vf8x\n\t"
        "sqc2 $vf9,0(%0)"
        :
        : "r"(result), "r"(a), "r"(b), "f"(weight)
        : "$8", "memory");
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_0017A420(Vector *result, const Vector *a, const Vector *b, float weight)
{
    int enabled = func_0019A4F0();

    EeVu0InterVectorXYZ(result, a, b, weight);
    if (enabled)
        func_0019A540();
}
