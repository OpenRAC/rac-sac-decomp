/* Initialize__14ApeSkeletonDef -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the IFF chunk callbacks used to load skeleton definitions.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int ContainerIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadBonesHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv(struct CReader *r, void *data);

void Initialize__14ApeSkeletonDef(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4C454B53,
        ContainerIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x44484B53,
        LoadHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x534E4F42,
        LoadBonesHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv, 0, 0, 1);
}
