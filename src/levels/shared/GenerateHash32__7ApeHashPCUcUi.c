/* GenerateHash32__7ApeHashPCUcUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hashes a block of bytes: each step multiplies by 31 and adds the next byte.
 */

unsigned int GenerateHash32__7ApeHashPCUcUi(const unsigned char *data, unsigned int size)
{
    unsigned int hash;
    unsigned int i;

    if (data == 0) return 0;
    hash = 0;
    for (i = 0; i < size; i++) {
        hash = hash * 31 + data[i];
    }
    return hash;
}
