/* DDSBigLong__Fi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swaps the four bytes of a big-endian 32-bit value.
 */

int DDSBigLong__Fi(int value)
{
    return ((unsigned int)value >> 24) | (((unsigned int)value >> 8) & 0xFF00) | ((value & 0xFF00) << 8) | (value << 24);
}
