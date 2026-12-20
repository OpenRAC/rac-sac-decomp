/* Mul__6AMtx44RC6AMtx44T1 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies two 4x4 matrices row by row (four vector products) into self
 * and returns self.
 */

extern void *Mul__5AVec4RC5AVec4RC6AMtx44(void *self, const void *v, const void *m);

void *Mul__6AMtx44RC6AMtx44T1(void *self, const void *a, const void *b)
{
    Mul__5AVec4RC5AVec4RC6AMtx44(self, a, b);
    Mul__5AVec4RC5AVec4RC6AMtx44((char *)self + 0x10, (char *)a + 0x10, b);
    Mul__5AVec4RC5AVec4RC6AMtx44((char *)self + 0x20, (char *)a + 0x20, b);
    Mul__5AVec4RC5AVec4RC6AMtx44((char *)self + 0x30, (char *)a + 0x30, b);
    return self;
}
