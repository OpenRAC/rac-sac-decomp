/* LOADER_RegisterIgnoreDataCB__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the handler of the ignore-data element with the level definition loader, then marks the
 * 33 ignore-data records as empty.
 */

typedef struct TiXmlElement TiXmlElement;
typedef int (*ApeXMLFunc)(TiXmlElement *element);

typedef struct IgnoreDataFile {
    int id;                                 /* 0x00 */
    char name[0x98];                        /* 0x04 */
} IgnoreDataFile;

extern const char D_FE_00124F38[];
extern IgnoreDataFile s_pIgnoreDataFiles[33];
extern int LOADER_IgnoreDataCB__FP12TiXmlElement(TiXmlElement *element);
extern void RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(const char *path, ApeXMLFunc func, int parseChildren);

void LOADER_RegisterIgnoreDataCB__Fv(void)
{
    int i;

    RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(D_FE_00124F38, LOADER_IgnoreDataCB__FP12TiXmlElement, 0);
    for (i = 0; i < 33; i++) {
        s_pIgnoreDataFiles[i].name[0] = 0;
        s_pIgnoreDataFiles[i].id = 0;
    }
}
