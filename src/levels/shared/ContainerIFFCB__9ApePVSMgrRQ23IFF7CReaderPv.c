/* ContainerIFFCB__9ApePVSMgrRQ23IFF7CReaderPv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the container chunk of the visibility sets by processing its
 * sub-chunks, which need no object of their own.
 * The result of that processing is dropped; the callback always returns 1.
 */

typedef struct CReader CReader;

extern int Process__Q23IFF7CReaderPv(CReader *reader, void *object);

int ContainerIFFCB__9ApePVSMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    Process__Q23IFF7CReaderPv(reader, 0);
    return 1;
}
