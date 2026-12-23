/* LoadFile__13TiXmlDocumentPCc13TiXmlEncoding -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the compiled form of an XML file: the extension of the name is replaced by
 * ".xmb" and the file of that name is opened and read.
 */

typedef struct TiXmlCursor {
    int row;                        /* 0x00 */
    int col;                        /* 0x04 */
} TiXmlCursor;

typedef struct TiXmlNode {
    const char *vtable;             /* 0x00 */
    int type;                       /* 0x04 */
    TiXmlCursor cursor;             /* 0x08 */
    struct TiXmlNode *parent;       /* 0x10 */
    unsigned int hash;              /* 0x14 */
    unsigned int flags;             /* 0x18 */
    int unk_1C;                     /* 0x1C */
} TiXmlNode;

typedef struct TiXmlElement {
    char pad_00[0x24];
} TiXmlElement;

typedef struct TiXmlDocument {
    int unk_00;                     /* 0x00 */
    TiXmlNode node;                 /* 0x04 */
    unsigned int error : 1;         /* 0x24 bit 0 */
    unsigned int logging : 1;       /* 0x24 bit 1 */
    unsigned int errorId : 8;       /* 0x24 bits 2..9 */
    unsigned int tabSize : 8;       /* 0x24 bits 10..17 */
    TiXmlCursor errorLocation;      /* 0x28 */
    char *binBuffer;                /* 0x30 */
    char fileName[0x80];            /* 0x34 */
    unsigned char dummyNext[16];    /* 0xB4 */
    TiXmlElement dummyElements[16][4]; /* 0xC4 */
} TiXmlDocument;

struct ApeFile;
struct TiXmlParsingData;

typedef struct FileVtable {
    char pad_00[0x10];
    short closeDelta;               /* 0x10 */
    short closeIndex;               /* 0x12 */
    int (*close)(void *self);       /* 0x14 */
    short readDelta;                /* 0x18 */
    short readIndex;                /* 0x1A */
    long long (*read)(void *self, void *buffer, int size, int unused); /* 0x1C */
    char pad_20[0x10];
    short lengthDelta;              /* 0x30 */
    short lengthIndex;              /* 0x32 */
    long long (*length)(void *self); /* 0x34 */
} FileVtable;

typedef struct ApeFile {
    char pad_000[0x110];
    const FileVtable *vtable;       /* 0x110 */
} ApeFile;

extern void SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding(
    TiXmlDocument *self, int err, const char *text, struct TiXmlParsingData *data, int encoding);
extern const char D_FE_00111DD0[];
extern const char D_FE_00112908[];
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern int Sprintf__9ApeStringPcPCce(char *dst, const char *format, ...);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern int LoadFile__13TiXmlDocumentP7ApeFile13TiXmlEncoding(TiXmlDocument *self, ApeFile *file, int encoding);

int LoadFile__13TiXmlDocumentPCc13TiXmlEncoding(TiXmlDocument *self, const char *fileName, int encoding)
{
    char name[0x80];
    const char *end = fileName + Strlen__9ApeStringPCc(fileName) - 1;
    const char *src;
    char *dst;
    ApeFile *file;

    while (end >= fileName && *end != '.')
        end--;
    src = fileName;
    dst = name;
    while (src < end)
        *dst++ = *src++;
    Sprintf__9ApeStringPcPCce(dst, D_FE_00112908);
    Strcpy__9ApeStringPcPCc(self->fileName, name);
    file = Open__7ApeFilePCcT1(name, D_FE_00111DD0);
    if (file != 0) {
        int loaded = LoadFile__13TiXmlDocumentP7ApeFile13TiXmlEncoding(self, file, encoding);

        file->vtable->close((char *)file + file->vtable->closeDelta);
        return loaded;
    }
    SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding(self, 2, 0, 0, 0);
    return 0;
}
