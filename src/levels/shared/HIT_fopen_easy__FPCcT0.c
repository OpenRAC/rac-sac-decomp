/* HIT_fopen_easy__FPCcT0 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a file by its name and mode, and returns the file object.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

struct ApeFile;

extern struct ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);

struct ApeFile *HIT_fopen_easy__FPCcT0(const char *name, const char *mode)
{
    return Open__7ApeFilePCcT1(name, mode);
}
