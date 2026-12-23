/* LoadHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the skeleton header chunk from an IFF reader, creates the skeleton
 * definition for the stored count and hands it back through the out pointer.
 */

struct IFF7CReader;

typedef struct ApeSkeletonHeader {
    unsigned int numBones;
} ApeSkeletonHeader;

extern void *memset(void *dst, int value, unsigned int size);
extern void Read__Q23IFF7CReaderRUcPCc(struct IFF7CReader *reader, unsigned char *value, const char *name);
extern void Read__Q23IFF7CReaderRUiPCc(struct IFF7CReader *reader, unsigned int *value, const char *name);
extern void *Create__14ApeSkeletonDefUi(unsigned int count);
extern const char D_FE_001343E0[];

/* The chunk starts with an unnamed byte that is not kept. */
static __inline__ void ReadHeader(struct IFF7CReader *reader, ApeSkeletonHeader *header)
{
    unsigned char marker;

    memset(header, 0, sizeof(ApeSkeletonHeader));
    Read__Q23IFF7CReaderRUcPCc(reader, &marker, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &header->numBones, D_FE_001343E0);
}

int LoadHdrIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv(struct IFF7CReader *reader, void **out)
{
    ApeSkeletonHeader header;

    ReadHeader(reader, &header);
    *out = Create__14ApeSkeletonDefUi(header.numBones);
    return 1;
}
