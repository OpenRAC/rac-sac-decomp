/* Mul__6AMtx44RC4AMtxRC6AMtx44 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies an affine matrix, widened to four by four, with a full matrix and
 * keeps the product in the object.
 */

typedef struct AMtx AMtx;

typedef struct AMtx44 {
    float m[4][4];                  /* 0x00 */
} AMtx44;

extern AMtx44 *__as__6AMtx44RC4AMtx(AMtx44 *self, const AMtx *from);
extern AMtx44 *Mul__6AMtx44RC6AMtx44T1(AMtx44 *self, const AMtx44 *a, const AMtx44 *b);

AMtx44 *Mul__6AMtx44RC4AMtxRC6AMtx44(AMtx44 *self, const AMtx *a, const AMtx44 *b)
{
    AMtx44 wide;

    __as__6AMtx44RC4AMtx(&wide, a);
    Mul__6AMtx44RC6AMtx44T1(self, &wide, b);
    return self;
}
