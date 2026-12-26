/* func_001797A0 -- 76 bytes.
 *
 * Copies a vector of four floats, sixteen bytes at a time, with interrupts off.
 * It is the boot copy of sceVu0CopyVector.
 *
 * SYSTEM BLOCK: the copy works in $a2 while $v1, $a0 and $a1 are free, like the
 * first of the four copies in func_001797F0 beside it; docs/system-blocks.md has
 * the evidence.
 */

typedef struct Vector {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector;

extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* One quadword in, one quadword out. */
static __inline__ void EeCopyVector(Vector *result, const Vector *vector)
{
    __asm__ __volatile__(
        "lq $6,0(%1)\n\t"
        "sq $6,0(%0)"
        :
        : "r"(result), "r"(vector)
        : "$6", "memory");
}

void func_001797A0(Vector *result, const Vector *vector)
{
    int enabled = func_0019A4F0();

    EeCopyVector(result, vector);
    if (enabled)
        func_0019A540();
}
