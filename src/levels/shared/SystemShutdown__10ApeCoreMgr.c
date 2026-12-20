/* SystemShutdown__10ApeCoreMgr -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the system shutdown diagnostic and reports success.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SetLOD__10AglTexturefff.c.
 */

struct ApeLog;

extern struct ApeLog D_FE_00130758;
extern const char D_FE_00131CE0[];
extern const char D_FE_00131E90[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int SystemShutdown__10ApeCoreMgr(void *self)
{
    Printf__6ApeLogPCce(&D_FE_00130758, D_FE_00131CE0, 0x143, D_FE_00131E90);
    return 1;
}
