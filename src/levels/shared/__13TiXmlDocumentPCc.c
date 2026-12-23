/* __13TiXmlDocumentPCc -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an XML document with the name of its file.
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

extern const char D_FE_00110010[];
extern const char _vt$13TiXmlDocument[];
extern TiXmlNode *__9TiXmlNodeQ29TiXmlNode8NodeType(TiXmlNode *self, int type);
extern void Clear__11TiXmlCursor(TiXmlCursor *self);
extern TiXmlElement *__12TiXmlElementPCc(TiXmlElement *self, const char *name);
extern void *memset(void *dst, int value, unsigned int size);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);

static __inline__ void ConstructRow(TiXmlElement *element)
{
    int i;

    for (i = 3; i != -1; i--) {
        __12TiXmlElementPCc(element, D_FE_00110010);
        element++;
    }
}

static __inline__ void ConstructElements(TiXmlElement (*row)[4])
{
    int i;

    for (i = 15; i != -1; i--) {
        ConstructRow(*row);
        row++;
    }
}

static __inline__ void ClearError(TiXmlDocument *self)
{
    self->error = 0;
    self->errorId = 0;
    self->errorLocation.col = 0;
    self->errorLocation.row = 0;
}

TiXmlDocument *__13TiXmlDocumentPCc(TiXmlDocument *self, const char *fileName)
{
    __9TiXmlNodeQ29TiXmlNode8NodeType(&self->node, 0);
    self->node.vtable = _vt$13TiXmlDocument;
    Clear__11TiXmlCursor(&self->errorLocation);
    ConstructElements(self->dummyElements);
    self->tabSize = 4;
    self->binBuffer = 0;
    self->logging = 0;
    Strncpy__9ApeStringPcPCci(self->fileName, fileName, 0x7F);
    ClearError(self);
    memset(self->dummyNext, 0, sizeof(self->dummyNext));
    return self;
}
