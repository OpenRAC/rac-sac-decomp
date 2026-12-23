/* LoadLevelsXML__11ApeLevelDefPCc -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a level XML file and parses its LevelData block, with optional
 * profiling around both steps. Returns the parse result, or 0 when the file
 * or its root block is missing.
 */

typedef struct TiXmlElement TiXmlElement;
typedef struct ApeLevelDefXMLLoader ApeLevelDefXMLLoader;

typedef struct TiXmlNode {
    char pad_00[0x20];
} TiXmlNode;

typedef struct TiXmlDocument {
    int unk_00;
    TiXmlNode node;                 /* 0x04 */
    char pad_24[0x9AC];
} TiXmlDocument;

extern unsigned char _11ApeProfiler$s_profiling;
extern ApeLevelDefXMLLoader *_11ApeLevelDef$s_lastXMLTagLoader;
extern char _11ApeLevelDef$s_lastFileName[];
extern const char D_FE_00111688[];
extern const char D_FE_00111698[];
extern const char D_FE_001116A8[];
extern const char D_FE_00111738[];
extern const char D_FE_00111758[];

extern TiXmlDocument *__13TiXmlDocumentPCc(TiXmlDocument *self, const char *name);
extern void _$_13TiXmlDocument(TiXmlDocument *self, int flags);
extern int LoadFile__13TiXmlDocument13TiXmlEncoding(TiXmlDocument *self, int encoding);
extern TiXmlElement *FirstChildElement__C9TiXmlNodePCc(const TiXmlNode *self, const char *name);
extern int ParseLevel__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern void Begin__11ApeProfilerPCc(const char *name);
extern void End__11ApeProfiler(void);

/* The variant of the search for a node that may be changed. */
static __inline__ TiXmlElement *FirstChildElement(TiXmlNode *self, const char *name)
{
    return FirstChildElement__C9TiXmlNodePCc(self, name);
}

int LoadLevelsXML__11ApeLevelDefPCc(const char *fileName)
{
    TiXmlDocument doc;
    int result = 0;

    __13TiXmlDocumentPCc(&doc, fileName);
    _11ApeLevelDef$s_lastXMLTagLoader = 0;
    if (_11ApeProfiler$s_profiling) {
        Begin__11ApeProfilerPCc(Make__9ApeStringPCce(D_FE_00111688, fileName));
    }
    if (LoadFile__13TiXmlDocument13TiXmlEncoding(&doc, 0)) {
        const char *rootName;
        TiXmlElement *root;

        Strcpy__9ApeStringPcPCc(_11ApeLevelDef$s_lastFileName, fileName);
        if (_11ApeProfiler$s_profiling) {
            Begin__11ApeProfilerPCc(Make__9ApeStringPCce(D_FE_00111698, fileName));
        }
        rootName = D_FE_001116A8;
        root = FirstChildElement(&doc.node, rootName);
        if (root != 0) {
            result = ParseLevel__11ApeLevelDefP12TiXmlElement(root);
        } else {
            Warn__6ApeLogPCce(D_FE_00111738, fileName, rootName);
        }
        if (_11ApeProfiler$s_profiling) {
            End__11ApeProfiler();
        }
    } else {
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_00111758, fileName));
    }
    if (_11ApeProfiler$s_profiling) {
        End__11ApeProfiler();
    }
    _$_13TiXmlDocument(&doc, 2);
    return result;
}
