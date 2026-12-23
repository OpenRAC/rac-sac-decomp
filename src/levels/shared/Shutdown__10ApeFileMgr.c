/* Shutdown__10ApeFileMgr -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unmounts the active zip directory if one is mounted, shuts down the file
 * system layer, and returns 1.
 */
extern unsigned short D_FE_00248054;
extern void UnmountDirectory__10ApeZipFileUs(unsigned short directory);
extern void _Shutdown__7ApeFile(void);

int Shutdown__10ApeFileMgr(void)
{
    if (D_FE_00248054 != 0)
        UnmountDirectory__10ApeZipFileUs(D_FE_00248054);
    _Shutdown__7ApeFile();
    return 1;
}
