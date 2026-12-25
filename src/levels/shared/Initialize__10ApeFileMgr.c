/* Initialize__10ApeFileMgr -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the directory prefix, starts the file system and mounts the image archive.
 * The pointer that the string copy returns is not used.
 */

extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void _Initialize__7ApeFile(void);
extern unsigned short MountDirectory__10ApeZipFilePCcT1Ui(const char *archive, const char *directory, unsigned int bufferSize);
extern const char D_FE_0012E6E0[];
extern char D_FE_00256869[];
extern const char D_FE_00130230[];
extern short D_FE_00248054;

static __inline__ void SetDirPrefix(const char *prefix)
{
    Strcpy__9ApeStringPcPCc(D_FE_00256869, prefix);
}

int Initialize__10ApeFileMgr(void)
{
    int handle;

    SetDirPrefix(D_FE_0012E6E0);
    _Initialize__7ApeFile();
    handle = MountDirectory__10ApeZipFilePCcT1Ui(D_FE_00130230, 0, 0x4000);
    D_FE_00248054 = handle;
    return 1;
}
