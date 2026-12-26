/* func_00179580 -- 100 bytes.
 *
 * Adds two vectors.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The sum of two vectors. */
static __inline__ void EeVu0AddVector(Vector *result, const Vector *a, const Vector *b)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\t"
        "vadd.xyzw $vf6,$vf4,$vf5\n\t"
        "sqc2 $vf6,0(%0)"
        :
        : "r"(result), "r"(a), "r"(b)
        : "memory");
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_00179580(Vector *result, const Vector *a, const Vector *b)
{
    int enabled = func_0019A4F0();

    EeVu0AddVector(result, a, b);
    if (enabled)
        func_0019A540();
}
