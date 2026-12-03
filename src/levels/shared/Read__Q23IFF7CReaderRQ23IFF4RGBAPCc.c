/* Read a fixed-size value through the IFF byte reader. */

struct CReader;
struct RGBA;
extern unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data,
                                             unsigned int size);

unsigned int Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(struct CReader *self, struct RGBA *value,
                                                 const char *label)
{
    return Read__Q23IFF7CReaderPvUi(self, value, 4);
}
