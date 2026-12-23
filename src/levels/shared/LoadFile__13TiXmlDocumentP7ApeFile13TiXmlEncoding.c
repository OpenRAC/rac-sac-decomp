/* LoadFile__13TiXmlDocumentP7ApeFile13TiXmlEncoding -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a compiled XML document from an open file and turns the offsets of its top
 * elements into addresses. Returns 0 when the file is missing, empty or of another kind.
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

/* The head of a compiled document. */
typedef struct BinHeader {
    char magic[4];                  /* 0x00 */
    char pad_04[0xC];
    unsigned short count;           /* 0x10 */
} BinHeader;

struct ApeMemStack;

extern const char D_FE_00112910[];
extern struct ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(struct ApeMemStack *self, unsigned int size);
extern void Free__11ApeMemStackPv(struct ApeMemStack *self, void *block);
extern int Strncmp__9ApeStringPCcT1i(const char *a, const char *b, int n);
extern void func_FE_005FA0(char *element, char *base);

/* The offsets of the elements follow the head, from the sixth word on. */
static __inline__ char **ElementAt(BinHeader *header, unsigned int i)
{
    return (char **)header + i + 5;
}

static __inline__ void ResetCursor(TiXmlCursor *cursor)
{
    cursor->col = -1;
    cursor->row = -1;
}

int LoadFile__13TiXmlDocumentP7ApeFile13TiXmlEncoding(TiXmlDocument *self, ApeFile *file, int encoding)
{
    long long length;
    char *buffer;
    unsigned int i;

    if (file == 0) {
        SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding(self, 2, 0, 0, 0);
        return 0;
    }
    ResetCursor(&self->node.cursor);
    length = file->vtable->length((char *)file + file->vtable->lengthDelta);
    if (length == 0) {
        SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding(self, 13, 0, 0, 0);
        return 0;
    }
    buffer = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), length + 1);
    buffer[0] = 0;
    if (file->vtable->read((char *)file + file->vtable->readDelta, buffer, length, 0) != length) {
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), buffer);
        SetError__13TiXmlDocumentiPCcP16TiXmlParsingData13TiXmlEncoding(self, 2, 0, 0, 0);
        return 0;
    }
    buffer[(int)length] = 0;
    if (Strncmp__9ApeStringPCcT1i(buffer, D_FE_00112910, 4) == 0) {
        self->binBuffer = buffer;
        for (i = 0; i < ((BinHeader *)buffer)->count; i++) {
            *ElementAt((BinHeader *)buffer, i) += (unsigned int)self->binBuffer;
            func_FE_005FA0(*ElementAt((BinHeader *)buffer, i), self->binBuffer);
        }
        self->node.flags |= 1;
        return 1;
    }
    return 0;
}
