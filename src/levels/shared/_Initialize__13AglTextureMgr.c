/* _Initialize__13AglTextureMgr -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the texture loader callbacks for the DXT, BMP and PS2 texture
 * chunks with the IFF reader.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int LoadDxtIFFCB__10AglTextureRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadBmpIFFCB__10AglTextureRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadPs2IFFCB__10AglTextureRQ23IFF7CReaderPv(struct CReader *r, void *data);

void _Initialize__13AglTextureMgr(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4E545844,
        LoadDxtIFFCB__10AglTextureRQ23IFF7CReaderPv, 0, 0, 0);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x504D4254,
        LoadBmpIFFCB__10AglTextureRQ23IFF7CReaderPv, 0, 0, 0);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x32535054,
        LoadPs2IFFCB__10AglTextureRQ23IFF7CReaderPv, 0, 0, 0);
}
