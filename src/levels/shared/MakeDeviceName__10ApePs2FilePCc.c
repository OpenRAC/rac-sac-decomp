/* MakeDeviceName__10ApePs2FilePCc -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the full device path of a file in a static buffer, with the
 * separators and version suffix the disc needs.
 */

extern unsigned long long D_FE_00226958;
extern char D_FE_002480B8[];

extern const char *MakeFileName__7ApeFilePCc(const char *name);
extern const char *GetSystemPath__10ApePs2File(void);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern char *Strcat__9ApeStringPcPCc(char *dst, const char *src);
extern char *Strupr__9ApeStringPc(char *text);
extern int Sprintf__9ApeStringPcPCce(char *out, const char *format, ...);
extern void MakeDosSeparator__7ApeFilePCcPc(const char *name, char *out);
extern void MakeUnixSeparator__7ApeFilePCcPc(const char *name, char *out);

const char *MakeDeviceName__10ApePs2FilePCc(const char *name)
{
    char path[0x100];

    Strcpy__9ApeStringPcPCc(path, MakeFileName__7ApeFilePCc(name));
    Strupr__9ApeStringPc(path);
    Sprintf__9ApeStringPcPCce(D_FE_002480B8, "%s/%s", GetSystemPath__10ApePs2File(), path);
    if (D_FE_00226958 & (1LL << 32)) {
        MakeDosSeparator__7ApeFilePCcPc(D_FE_002480B8, D_FE_002480B8);
        Strcat__9ApeStringPcPCc(D_FE_002480B8, ";1");
    } else {
        MakeUnixSeparator__7ApeFilePCcPc(D_FE_002480B8, D_FE_002480B8);
    }
    return D_FE_002480B8;
}
