/* func_001798A8 -- 80 bytes.
 *
 * Converts a vector to integers.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector converted to integers. */
static __inline__ void EeVu0FTOI0Vector(Vector *result, const Vector *vector)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "vftoi0.xyzw $vf5,$vf4\n\t"
        "sqc2 $vf5,0(%0)"
        :
        : "r"(result), "r"(vector)
        : "memory");
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_001798A8(Vector *result, const Vector *vector)
{
    int enabled = func_0019A4F0();

    EeVu0FTOI0Vector(result, vector);
    if (enabled)
        func_0019A540();
}
