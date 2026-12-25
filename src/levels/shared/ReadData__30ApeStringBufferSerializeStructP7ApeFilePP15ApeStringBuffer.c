/* ReadData__30ApeStringBufferSerializeStructP7ApeFilePP15ApeStringBuffer -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the three-word header of a saved string buffer, then creates a
 * buffer of the saved size and reads its characters. Warns when the saved
 * buffer is empty. The first header word is read but not used.
 * The results of the file reads are not checked.
 */

typedef struct ApeStringBuffer {
    char *data;                 /* 0x00 */
    int used;                   /* 0x04 */
    int capacity;               /* 0x08 */
    unsigned char canGrow;      /* 0x0C */
    char pad_0D[0x3];
    int stringCount;            /* 0x10 */
    unsigned char field_14;     /* 0x14 */
} ApeStringBuffer;

struct ApeFile;

struct FileVtable {
    char pad_00[0x18];
    short readDelta;            /* 0x18 */
    short readIndex;            /* 0x1A */
    int (*read)(void *self, void *data, int size, int flags);   /* 0x1C */
};

typedef struct ApeFile {
    char name[0x110];                   /* 0x00 */
    const struct FileVtable *vtable;    /* 0x110 */
} ApeFile;

typedef struct SerializeStruct {
    int field_00;               /* 0x00 */
    int size;                   /* 0x04 */
    int used;                   /* 0x08 */
} SerializeStruct;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApeStringBuffer *__15ApeStringBufferUibT2(void *self, unsigned int size, int canGrow, int flag);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char D_FE_0012FF88[];

static __inline__ int Read(ApeFile *file, void *data, int size)
{
    return file->vtable->read((char *)file + file->vtable->readDelta, data, size, 0);
}

void ReadData__30ApeStringBufferSerializeStructP7ApeFilePP15ApeStringBuffer(SerializeStruct *self, ApeFile *file, ApeStringBuffer **out)
{
    int header;

    Read(file, &header, 4);
    Read(file, &self->size, 4);
    Read(file, &self->used, 4);
    if (self->used != 0) {
        *out = __15ApeStringBufferUibT2(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeStringBuffer), 0, 16), self->size, 0, 0);
        (*out)->used = self->used;
        Read(file, (*out)->data, self->size);
    } else {
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_0012FF88, file->name));
    }
}
