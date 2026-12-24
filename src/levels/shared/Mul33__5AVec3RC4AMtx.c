/* Mul33__5AVec3RC4AMtx -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the vector by the matrix, through the shared 3x3 helper,
 * and returns the vector.
 *
 * Adapted from src/levels/shared/Transform__8ApeAABoxRC4AMtx.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

struct AVec3;
struct AMtx;

extern struct AVec3 *Mul33__5AVec3RC5AVec3RC4AMtx(struct AVec3 *self, const struct AVec3 *v, const struct AMtx *m);

struct AVec3 *Mul33__5AVec3RC4AMtx(struct AVec3 *self, const struct AMtx *m)
{
    return Mul33__5AVec3RC5AVec3RC4AMtx(self, self, m);
}
