/* Initialize__9ApePVSMgr -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the IFF chunk callbacks used to load the potentially visible
 * set manager data.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__14ApeSkeletonDef.c.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int ContainerIFFCB__9ApePVSMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadRegionIFFCB__9ApePVSMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);

void Initialize__9ApePVSMgr(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x20535650,
        ContainerIFFCB__9ApePVSMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x48535650,
        LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x52535650,
        LoadRegionIFFCB__9ApePVSMgrRQ23IFF7CReaderPv, 0, 0, 1);
}
