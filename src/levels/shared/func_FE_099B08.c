/* func_FE_099B08 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the loader of the tag chunk with the IFF reader. Always returns 1.
 */

typedef unsigned int u32;
typedef struct CReader CReader;
typedef int (*ChunkReader)(CReader *reader, void *parent);

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(u32 tag, ChunkReader read, const char *name, const char *alias, int replace);
extern int LoadTagIFFCB__9ApeTagMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);

int func_FE_099B08(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x47415441, LoadTagIFFCB__9ApeTagMgrRQ23IFF7CReaderPv, 0, 0, 1);
    return 1;
}
