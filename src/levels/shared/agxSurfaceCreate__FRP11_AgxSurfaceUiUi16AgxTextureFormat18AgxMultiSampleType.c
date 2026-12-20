/* agxSurfaceCreate__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a one-time message the first time it is called; later calls do nothing.
 */

struct ApeLog;
struct _AgxSurface;

extern struct ApeLog D_FE_00126D78;
extern char D_FE_001276A8[];
extern char D_FE_001276D0[];
extern signed char D_FE_002566DD;
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSurfaceCreate__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType(struct _AgxSurface *surface, unsigned int w, unsigned int h, int fmt, int ms)
{
    if (!D_FE_002566DD) {
        D_FE_002566DD = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_001276A8, 0x12, D_FE_001276D0);
    }
}
