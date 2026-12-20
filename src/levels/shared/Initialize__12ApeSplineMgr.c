/* Initialize__12ApeSplineMgr -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the IFF chunk callbacks used to load spline manager data.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__14ApeSkeletonDef.c.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int ContainerIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int HeaderIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int PointIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);

void Initialize__12ApeSplineMgr(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4E4C5053,
        ContainerIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x484C5053,
        HeaderIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x504C5053,
        PointIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv, 0, 0, 1);
}
