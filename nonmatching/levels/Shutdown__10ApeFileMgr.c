/* Shutdown__10ApeFileMgr -- 52 bytes. FE.REL 0x0A1CB8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2; 4 of 13 words differ.
 * Retail loads the global into a different temporary than the compiled
 * code, copies it into the argument register in the call delay slot, and
 * keeps the table base in another register. The compiled code loads the
 * global directly into the argument register and leaves a nop in the delay
 * slot. The first instruction already differs, so this is register
 * allocation.
 *
 * Unmounts the active zip directory if one is mounted, shuts down the file
 * system layer, and returns 1.
 *
 * Reopen with the unmount argument declared as a wider or differently typed
 * parameter, or the global read directly in the condition and the call
 * without the local, so the loaded value is not forced straight into the
 * argument register.
 */
extern unsigned short D_FE_00248054;
extern void UnmountDirectory__10ApeZipFileUs(unsigned short directory);
extern void _Shutdown__7ApeFile(void);

int Shutdown__10ApeFileMgr(void)
{
    unsigned int directory = D_FE_00248054;

    if (directory != 0)
        UnmountDirectory__10ApeZipFileUs((unsigned short)directory);
    _Shutdown__7ApeFile();
    return 1;
}
