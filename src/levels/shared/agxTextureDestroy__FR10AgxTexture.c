/* agxTextureDestroy__FR10AgxTexture -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the texture destroy diagnostic once, guarded by a static flag.
 *
 * Adapted from src/levels/shared/agxSetZWriteEnable__Fb.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

struct ApeLog;

extern signed char D_FE_002566DA;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127570[];
extern const char D_FE_00127620[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxTextureDestroy__FR10AgxTexture(int enable)
{
    if (!D_FE_002566DA) {
        D_FE_002566DA = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127570, 0x31, D_FE_00127620);
    }
}
