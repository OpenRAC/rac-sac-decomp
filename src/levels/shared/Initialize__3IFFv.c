/* Initialize__3IFFv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers two IFF chunk readers for the form and platform chunks, clears
 * the IFF swap data mode flag and returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SOUND_Register__Fv.c.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int ProcessFORM__Q23IFF9ChunkDescRQ23IFF7CReaderPv();
extern int ProcessPLAT__Q23IFF9ChunkDescRQ23IFF7CReaderPv();
extern unsigned char _3IFF$s_iffSwapDataMode;

int Initialize__3IFFv(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4D524F46,
        ProcessFORM__Q23IFF9ChunkDescRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x54414C50,
        ProcessPLAT__Q23IFF9ChunkDescRQ23IFF7CReaderPv, 0, 0, 1);
    _3IFF$s_iffSwapDataMode = 0;
    return 1;
}
