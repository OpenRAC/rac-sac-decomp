/* FindFirst__10ApePs2FilePCcT1PcPb -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads none of its parameters and searches nothing: returns 0 when the global
 * flag selects the disc, otherwise -1.
 */

extern unsigned long long D_FE_00226958;

int FindFirst__10ApePs2FilePCcT1PcPb(const char *path, const char *pattern, char *name, unsigned char *isDirectory)
{
    return (D_FE_00226958 & 0x100000000ULL) ? 0 : -1;
}
