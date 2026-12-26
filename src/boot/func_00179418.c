/* func_00179418 -- 112 bytes.
 *
 * Divides the four components of a vector by a number.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector divided by a number. */
static __inline__ void EeVu0DivVector(Vector *result, const Vector *vector, float divisor)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2.ni $8,$vf5\n\t"
        "vdiv Q,$vf0w,$vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf4,$vf4,Q\n\t"
        "sqc2 $vf4,0(%0)"
        :
        : "r"(result), "r"(vector), "f"(divisor)
        : "$8", "memory");
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_00179418(Vector *result, const Vector *vector, float divisor)
{
    int enabled = func_0019A4F0();

    EeVu0DivVector(result, vector, divisor);
    if (enabled)
        func_0019A540();
}
