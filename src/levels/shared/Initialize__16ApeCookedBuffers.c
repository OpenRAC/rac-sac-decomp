/* Initialize__16ApeCookedBuffers -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the current-loading cooked buffer pointer, registers the BLK and
 * BUFS IFF chunk callbacks, and returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__9ApePVSMgr.c.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int ApeCookedBuffer_LoadBlkIFFCB__FRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int ApeCookedBuffer_LoadBufsIFFCB__FRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int _16ApeCookedBuffers$s_pCurrentLoading;

int Initialize__16ApeCookedBuffers(void)
{
    _16ApeCookedBuffers$s_pCurrentLoading = 0;
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4B4C4254,
        ApeCookedBuffer_LoadBlkIFFCB__FRQ23IFF7CReaderPv, 0, 0, 0);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4B4F4F43,
        ApeCookedBuffer_LoadBufsIFFCB__FRQ23IFF7CReaderPv, 0, 0, 0);
    return 1;
}
