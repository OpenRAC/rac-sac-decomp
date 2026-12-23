/* func_FE_0A8358 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the disc media mode from the disc type once, then selects it.
 */

#define DISK_PS2_CD 0x12
#define DISK_PS2_DVD 0x14

extern int D_FE_0010A510;
extern const char D_FE_00131D40[];
extern int sceCdGetDiskType(void);
extern int sceCdMmode(int media);
extern void Warn__6ApeLogPCce(const char *format, ...);

static __inline__ int GetMediaMode(void)
{
    int type = sceCdGetDiskType();

    switch (type) {
    case DISK_PS2_CD:
        return 1;
    case DISK_PS2_DVD:
        return 2;
    default:
        Warn__6ApeLogPCce(D_FE_00131D40, type);
        return 2;
    }
}

void func_FE_0A8358(void)
{
    if (D_FE_0010A510 == -1)
        D_FE_0010A510 = GetMediaMode();
    sceCdMmode(D_FE_0010A510);
}
