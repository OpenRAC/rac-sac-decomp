/* LevelIncludeCB__11ApeLevelDefP12TiXmlElement -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML element callback for an include entry: hashes the element's named
 * attribute and appends the hash to the last level definition's list. Warns
 * and reports failure when the attribute is missing.
 */

struct TiXmlElement;

typedef struct ApeLevelDef {
    char pad_000[0x80];         /* 0x000 */
} ApeLevelDef;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;
extern const char D_FE_00111B80[];
extern const char D_FE_00111BC0[];

extern const char *Attribute__C12TiXmlElementPCc(const struct TiXmlElement *self, const char *name);
extern void Warn__6ApeLogPCce(const char *fmt, ...);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *name);
extern int Append__t9ApeTArray1ZUiRCUi(void *self, const unsigned int *value);

int LevelIncludeCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element)
{
    const char *name = Attribute__C12TiXmlElementPCc(element, D_FE_00111B80);

    if (name != 0) {
        unsigned int hash = GenerateHash32__7ApeHashPCc(name);

        Append__t9ApeTArray1ZUiRCUi((char *)_11ApeLevelDef$s_lastLevelDef + 0x80, &hash);
        return 1;
    }
    Warn__6ApeLogPCce(D_FE_00111BC0);
    return 0;
}
