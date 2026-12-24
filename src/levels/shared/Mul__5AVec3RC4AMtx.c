/* Mul__5AVec3RC4AMtx -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the vector by the matrix, through the shared helper, and
 * returns the vector.
 *
 * Adapted from src/levels/shared/Transform__8ApeAABoxRC4AMtx.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern void *Mul__5AVec3RC5AVec3RC4AMtx(void *, void *, unsigned long long);

void *Mul__5AVec3RC4AMtx(unsigned char (*argument1) [16], unsigned long long argument2)
{
    return Mul__5AVec3RC5AVec3RC4AMtx(argument1, (unsigned int *)argument1, argument2);
}
