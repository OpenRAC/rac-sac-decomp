/* Mul__6AMtx33RC4AMtxT1 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies two 3x3 matrices row by row (three vector products) into self
 * and returns self.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Mul__6AMtx44RC6AMtx44T1.c.
 */

extern void *Mul33__5AVec3RC5AVec3RC4AMtx(void *self, const void *v, const void *m);

void *Mul__6AMtx33RC4AMtxT1(void *self, const void *a, const void *b)
{
    Mul33__5AVec3RC5AVec3RC4AMtx(self, a, b);
    Mul33__5AVec3RC5AVec3RC4AMtx((char *)self + 0x10, (char *)a + 0x10, b);
    Mul33__5AVec3RC5AVec3RC4AMtx((char *)self + 0x20, (char *)a + 0x20, b);
    return self;
}
