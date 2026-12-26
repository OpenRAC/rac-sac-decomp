/* LoadALIBIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of an animation library file and makes the library hash it
 * holds the current one. The byte in front of the hash is read only to step
 * over it, and the results of both reads are dropped.
 */

typedef struct CReader CReader;

extern unsigned int _19ApeAnimationLibrary$m_animLibrary;
extern char D_FE_0012E300[];
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, unsigned int *value, const char *name);

int LoadALIBIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    unsigned char firstByte;
    unsigned int libraryHash;

    Read__Q23IFF7CReaderRUcPCc(reader, &firstByte, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &libraryHash, D_FE_0012E300);
    _19ApeAnimationLibrary$m_animLibrary = libraryHash;
    return 1;
}
