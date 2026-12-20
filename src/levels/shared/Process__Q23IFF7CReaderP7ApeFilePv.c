/* Process__Q23IFF7CReaderP7ApeFilePv -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the IFF reader on the file, runs its process step on the caller's
 * buffer, closes the reader again and reports success.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1241B8.c.
 */
struct IFF7CReader;
struct ApeFile;

extern void Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(struct IFF7CReader *reader,
                                                              struct ApeFile *file, int flags);
extern void Process__Q23IFF7CReaderPv(struct IFF7CReader *reader, void *buffer);
extern void Close__Q23IFF7CReader(struct IFF7CReader *reader);

int Process__Q23IFF7CReaderP7ApeFilePv(struct IFF7CReader *reader, struct ApeFile *file, void *buffer)
{
    Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(reader, file, 0);
    Process__Q23IFF7CReaderPv(reader, buffer);
    Close__Q23IFF7CReader(reader);
    return 1;
}
