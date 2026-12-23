/* Open__10ApePs2FilePCcT1 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a file object and opens it for reading, with a read buffer, or for
 * writing; returns null when the file cannot be opened.
 */

struct ApePs2File;

typedef struct ApePs2FileVtable {
    char pad_00[8];                                             /* 0x00 */
    short destroyOffset;                                        /* 0x08 */
    short destroyIndex;                                         /* 0x0A */
    void (*destroy)(void *self, int mode);                      /* 0x0C */
    char pad_10[0x20];                                          /* 0x10 */
    short getSizeOffset;                                        /* 0x30 */
    short getSizeIndex;                                         /* 0x32 */
    int (*getSize)(void *self);                                 /* 0x34 */
} ApePs2FileVtable;

typedef struct ApePs2FileBuffer {
    void *data;         /* 0x00 */
    unsigned int size;  /* 0x04 */
    int start;          /* 0x08 */
    int end;            /* 0x0C */
} ApePs2FileBuffer;

typedef struct ApePs2File {
    char name[0x100];               /* 0x000 */
    unsigned int position;          /* 0x100 */
    char pad_104[0xC];              /* 0x104 */
    const ApePs2FileVtable *vtable; /* 0x110 */
    char pad_114[4];                /* 0x114 */
    int fd;                         /* 0x118 */
    int size;                       /* 0x11C */
    char pad_120[4];                /* 0x120 */
    ApePs2FileBuffer buffer;        /* 0x124 */
    char pad_134[4];                /* 0x134 */
} ApePs2File;                       /* 0x138 */

typedef struct ApeFileGlobals {
    unsigned char pad_bit0 : 1;
    unsigned char quiet : 1;
} ApeFileGlobals;

extern unsigned long long D_FE_00226958;
extern ApeFileGlobals _7ApeFile$s_Globals;
extern const ApePs2FileVtable _vt$10ApePs2File;

extern const char *MakeDeviceName__10ApePs2FilePCc(const char *name);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApePs2File *__7ApeFilePCc(ApePs2File *self, const char *name);
extern int IsReadMode__7ApeFilePCc(const char *mode);
extern int sceOpen(const char *name, int flags, ...);
extern const char *apePs2FileGetErrorString__Fi(int error);
extern void Warn__6ApeLogPCce(const char *format, ...);

static __inline__ void InitBuffer(ApePs2FileBuffer *buffer)
{
    buffer->data = 0;
    buffer->size = 0;
    buffer->start = -1;
    buffer->end = -1;
}

static __inline__ void AllocBuffer(ApePs2FileBuffer *buffer, unsigned int size)
{
    buffer->size = size;
    buffer->data = _Alloc__6ApeMemUi10ApeMemPooli(size, 1, 0x10);
}

static __inline__ ApePs2File *ConstructFile(ApePs2File *self, const char *name)
{
    __7ApeFilePCc(self, name);
    self->vtable = &_vt$10ApePs2File;
    self->fd = 0;
    self->size = 0;
    InitBuffer(&self->buffer);
    return self;
}

static __inline__ void DeleteFile(ApePs2File *file)
{
    if (file != 0) {
        file->vtable->destroy((char *)file + file->vtable->destroyOffset, 3);
    }
}

ApePs2File *Open__10ApePs2FilePCcT1(const char *name, const char *mode)
{
    ApePs2File *file;

    name = MakeDeviceName__10ApePs2FilePCc(name);
    Make__9ApeStringPCce("%s - Open\n", name);
    file = ConstructFile(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApePs2File), 0, 0x10), name);

    if (IsReadMode__7ApeFilePCc(mode)) {
        file->fd = sceOpen(name, 1);
        if (file->fd >= 0) {
            file->size = file->vtable->getSize((char *)file + file->vtable->getSizeOffset);
            AllocBuffer(&file->buffer, 0x2000);
        }
    } else if (!(D_FE_00226958 & (1LL << 32))) {
        file->fd = sceOpen(name, 0x202);
    }

    if (file->fd < 0) {
        if (!_7ApeFile$s_Globals.quiet) {
            Warn__6ApeLogPCce("ApeFile: Failed to open:'%s' (err=%s)\n", name, apePs2FileGetErrorString__Fi(file->fd));
        }
        DeleteFile(file);
        return 0;
    }
    return file;
}
