/* SOUND_Register__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers three IFF chunk readers for the sound subsystem.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__14ApeSkeletonDef.c.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int D_FE_00012F80();
extern int D_FE_00012FB0();
extern int D_FE_000130A0();

void SOUND_Register__Fv(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x464B4253,
        D_FE_00012F80, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x484B4253,
        D_FE_00012FB0, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x444B4253,
        D_FE_000130A0, 0, 0, 1);
}
