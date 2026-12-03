/* Read a fixed-size value through the IFF byte reader. */

struct CReader;
struct ChunkHdr;
extern unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data,
                                             unsigned int size);

unsigned int Read__Q23IFF7CReaderRQ23IFF8ChunkHdrPCc(struct CReader *self, struct ChunkHdr *value,
                                                     const char *label)
{
    return Read__Q23IFF7CReaderPvUi(self, value, 8);
}
