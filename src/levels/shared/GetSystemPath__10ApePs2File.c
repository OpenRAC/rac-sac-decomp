/* GetSystemPath__10ApePs2File -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the path prefix of the file system. When the global
 * flag is set this is the disc, otherwise the host directory.
 */

extern unsigned long long D_FE_00226958;
extern const char D_FE_00132338[];
extern const char D_FE_00132340[];

const char *GetSystemPath__10ApePs2File(void)
{
    if (D_FE_00226958 & 0x100000000ULL) {
        return D_FE_00132338;
    }
    return D_FE_00132340;
}
