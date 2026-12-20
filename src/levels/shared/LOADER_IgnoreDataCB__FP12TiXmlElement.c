/* LOADER_IgnoreDataCB__FP12TiXmlElement -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML loader callback: when the element carries the named attribute, copies
 * its string into the next free slot of the ignore-file table and records the
 * current level definition pointer after that slot.
 */

typedef struct TiXmlElement TiXmlElement;

extern char D_FE_00124F58[];
extern char D_FE_001E14FC[];
extern unsigned int s_totalIgnoreFiles;
extern void *_11ApeLevelDef$s_lastLevelDef;

extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);

int LOADER_IgnoreDataCB__FP12TiXmlElement(TiXmlElement *e)
{
    const char *name = Attribute__C12TiXmlElementPCc(e, D_FE_00124F58);

    if (name != 0) {
        unsigned int total = s_totalIgnoreFiles;

        if (total < 0x21) {
            void *def = _11ApeLevelDef$s_lastLevelDef;

            Strcpy__9ApeStringPcPCc(D_FE_001E14FC + total * 0x9C, name);
            *(void **)(D_FE_001E14FC + s_totalIgnoreFiles * 0x9C - 4) = def;
            s_totalIgnoreFiles++;
        }
    }
    return 1;
}
