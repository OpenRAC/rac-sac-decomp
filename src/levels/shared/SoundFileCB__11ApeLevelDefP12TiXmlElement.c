/* SoundFileCB__11ApeLevelDefP12TiXmlElement -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback: when a level definition is current, appends copies of the
 * element's sound file name and bank id to the level's two sound lists.
 */

typedef struct TiXmlElement TiXmlElement;

struct ApeArray {
    void **items;                   /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    char pad_08[0xC];
};

typedef struct ApeLevelDef {
    char pad_00[0x148];
    struct ApeArray soundFiles;     /* 0x148 */
    struct ApeArray soundBankIds;   /* 0x15C */
} ApeLevelDef;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

/* The XML attribute names of the retail module; they have no exported name. */
extern char D_FE_00111B70[];
extern char D_FE_00111DE8[];

extern char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern int Append__t9ApeTArray1ZPcRCPc(struct ApeArray *self, char **item);

int SoundFileCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;
    char *src;
    char *file;
    char *bank;

    if (def == 0) {
        return 0;
    }
    src = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B70);
    if (src == 0) {
        return 0;
    }
    file = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(src) + 1, 0, 0x10);
    Strcpy__9ApeStringPcPCc(file, src);
    file[Strlen__9ApeStringPCc(src)] = 0;
    Append__t9ApeTArray1ZPcRCPc(&def->soundFiles, &file);

    src = Attribute__C12TiXmlElementPCc(elem, D_FE_00111DE8);
    if (src == 0) {
        return 0;
    }
    bank = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(src) + 1, 0, 0x10);
    Strcpy__9ApeStringPcPCc(bank, src);
    bank[Strlen__9ApeStringPCc(src)] = 0;
    Append__t9ApeTArray1ZPcRCPc(&def->soundBankIds, &bank);
    return 1;
}
