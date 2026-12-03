struct IFFReader;
extern const char D_FE_12E288[];
extern unsigned int D_FE_256820;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

int LoadALIEIFFCB__19ApeAnimationLibraryRQ23IFF7CReaderPv(struct IFFReader *reader, void *context)
{
    D_FE_256820 = GenerateHash32__7ApeHashPCc(D_FE_12E288);
    return 1;
}
