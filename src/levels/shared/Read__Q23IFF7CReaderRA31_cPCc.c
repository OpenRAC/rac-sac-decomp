/* Read a fixed-size value through the IFF byte reader. */

struct CReader;
extern unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data,
                                             unsigned int size);

unsigned int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *self, char (*value)[32],
                                           const char *label)
{
    return Read__Q23IFF7CReaderPvUi(self, value, sizeof(*value));
}
