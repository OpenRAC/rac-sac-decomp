/* Initialize__12ApeAnimation -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the animation and animation-library IFF chunk loaders, then
 * creates the default animation library and gives it its default name.
 */

struct CReader;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern unsigned int GetDefaultLibraryHash__19ApeAnimationLibrary(void);
extern void *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern void SetAnimationLibraryName__19ApeAnimationLibraryUi(unsigned int hash);
extern int LoadANIMIFFCB__10ApeAnimDefRQ23IFF7CReaderPv(struct CReader *reader, void *context);
extern int LoadALIBIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv(struct CReader *reader, void *context);
extern int LoadALIEIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv(struct CReader *reader, void *context);

void Initialize__12ApeAnimation(void)
{
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4D494E41, LoadANIMIFFCB__10ApeAnimDefRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x42494C41, LoadALIBIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x45494C41, LoadALIEIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv, 0, 0, 1);
    GetAnimationLibrary__19ApeAnimationLibraryUi(GetDefaultLibraryHash__19ApeAnimationLibrary());
    SetAnimationLibraryName__19ApeAnimationLibraryUi(GetDefaultLibraryHash__19ApeAnimationLibrary());
}
