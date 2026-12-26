/* func_001798F8 -- 80 bytes.
 *
 * Converts a vector from fixed point with four fraction bits.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector converted from fixed point with four fraction bits. */
static __inline__ void EeVu0ITOF4Vector(Vector *result, const Vector *vector)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "vitof4.xyzw $vf5,$vf4\n\t"
        "sqc2 $vf5,0(%0)"
        :
        : "r"(result), "r"(vector)
        : "memory");
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_001798F8(Vector *result, const Vector *vector)
{
    int enabled = func_0019A4F0();

    EeVu0ITOF4Vector(result, vector);
    if (enabled)
        func_0019A540();
}
