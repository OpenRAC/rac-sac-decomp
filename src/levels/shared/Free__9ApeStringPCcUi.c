/* Free__9ApeStringPCcUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases a string that was allocated from the default pool; a null
 * string is ignored. The second parameter is not used.
 */

extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

void Free__9ApeStringPCcUi(const char *str, unsigned int size)
{
    if (str != 0) {
        _Free__6ApeMemPv10ApeMemPool((void *)str, 0);
    }
}
