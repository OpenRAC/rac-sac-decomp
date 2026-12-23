/* Delete__10ApePs2FilePCc -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deletes a file by name and warns when the system call fails; does nothing
 * when files come from the disc.
 */

extern unsigned long long D_FE_00226958;

extern const char *MakeDeviceName__10ApePs2FilePCc(const char *name);
extern int sceRemove(const char *name);
extern const char *apePs2FileGetErrorString__Fi(int error);
extern void Warn__6ApeLogPCce(const char *format, ...);

int Delete__10ApePs2FilePCc(const char *name)
{
    int result;

    if (D_FE_00226958 & (1LL << 32)) {
        return 0;
    }
    name = MakeDeviceName__10ApePs2FilePCc(name);
    result = sceRemove(name);
    if (result < 0) {
        Warn__6ApeLogPCce("ApeFile: Failed to delete:'%s' (err=%s)\n", name, apePs2FileGetErrorString__Fi(result));
    }
    return result;
}
