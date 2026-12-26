/* func_001791F0 -- 108 bytes.
 *
 * Returns the dot product of the first three components of two vectors.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The dot product of the first three components. */
static __inline__ float EeVu0InnerProduct(const Vector *a, const Vector *b)
{
    float product;

    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\t"
        "vmul.xyz $vf5,$vf4,$vf5\n\t"
        "vaddy.x $vf5,$vf5,$vf5y\n\t"
        "vaddz.x $vf5,$vf5,$vf5z\n\t"
        "qmfc2.ni $2,$vf5\n\t"
        "mtc1 $2,%0"
        : "=f"(product)
        : "r"(a), "r"(b)
        : "$2");
    return product;
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

float func_001791F0(const Vector *a, const Vector *b)
{
    int enabled = func_0019A4F0();
    float product = EeVu0InnerProduct(a, b);

    if (enabled)
        func_0019A540();
    return product;
}
