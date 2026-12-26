/* Mul__4AMtxRC4AMtxT1 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the product of two placement matrices: the three axes and the translation of
 * the first go through the second. The last column of the result is that of the first.
 * Returns the result.
 */

typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 row[4]; } AMtx;

/* The product of two placement matrices. */
static __inline__ void EeVu0MulPlacement(AMtx *self, const AMtx *a, const AMtx *b)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%2)\n\t"
        "lqc2 $vf5,0x10(%2)\n\t"
        "lqc2 $vf6,0x20(%2)\n\t"
        "lqc2 $vf7,0x30(%2)\n\t"
        "lqc2 $vf8,0(%1)\n\t"
        "lqc2 $vf9,0x10(%1)\n\t"
        "lqc2 $vf10,0x20(%1)\n\t"
        "lqc2 $vf11,0x30(%1)\n\t"
        "vmulax.xyz ACC,$vf4,$vf8x\n\t"
        "vmadday.xyz ACC,$vf5,$vf8y\n\t"
        "vmaddz.xyz $vf8,$vf6,$vf8z\n\t"
        "vmulax.xyz ACC,$vf4,$vf9x\n\t"
        "vmadday.xyz ACC,$vf5,$vf9y\n\t"
        "vmaddz.xyz $vf9,$vf6,$vf9z\n\t"
        "vmulax.xyz ACC,$vf4,$vf10x\n\t"
        "vmadday.xyz ACC,$vf5,$vf10y\n\t"
        "vmaddz.xyz $vf10,$vf6,$vf10z\n\t"
        "vmulaw.xyz ACC,$vf7,$vf0w\n\t"
        "vmaddax.xyz ACC,$vf4,$vf11x\n\t"
        "vmadday.xyz ACC,$vf5,$vf11y\n\t"
        "vmaddz.xyz $vf11,$vf6,$vf11z\n\t"
        "sqc2 $vf8,0(%0)\n\t"
        "sqc2 $vf9,0x10(%0)\n\t"
        "sqc2 $vf10,0x20(%0)\n\t"
        "sqc2 $vf11,0x30(%0)"
        :
        : "r"(self), "r"(a), "r"(b)
        : "memory");
}

AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b)
{
    EeVu0MulPlacement(self, a, b);
    return self;
}
