/* Read a fixed-size value through the IFF byte reader. */

struct CReader;
extern unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data,
                                             unsigned int size);

unsigned int Read__Q23IFF7CReaderRfPCc(struct CReader *self, float *value,
                                       const char *label)
{
    return Read__Q23IFF7CReaderPvUi(self, value, sizeof(*value));
}
