/* Read a fixed-size value through the IFF byte reader. */

struct CReader;
struct Float4;
extern unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data,
                                             unsigned int size);

unsigned int Read__Q23IFF7CReaderRQ23IFF6Float4PCc(struct CReader *self, struct Float4 *value,
                                                   const char *label)
{
    return Read__Q23IFF7CReaderPvUi(self, value, 16);
}
