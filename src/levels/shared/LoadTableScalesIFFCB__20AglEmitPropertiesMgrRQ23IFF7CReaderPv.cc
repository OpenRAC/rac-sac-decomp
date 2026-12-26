/* LoadTableScalesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the chunk with the scale table of an emitter: how much the size varies, kept between 0 and 1, and then
 * the scales up to the end of the chunk. The first scale is also stored as the second one, so that a table of
 * one entry can be read as two. The version byte at the start of the chunk is read, and nothing uses it.
 */

typedef struct CReader CReader;

typedef struct AglPtlScaleTable {
    short refCount;                 /* 0x00 */
    const void *vtable;             /* 0x04 */
    int count;                      /* 0x08 */
    float variance;                 /* 0x0C */
    float scales[16];               /* 0x10 */
} AglPtlScaleTable;

typedef struct AglEmitProperties {
    char pad_00[0x5C];
    AglPtlScaleTable *scaleTable;   /* 0x5C */
} AglEmitProperties;

typedef struct ScaleTableHeader {
    float variance;                 /* 0x00 */
} ScaleTableHeader;

extern "C" {
extern const int _vt$16AglPtlScaleTable[];
extern const char D_FE_001295B0[];
extern const char D_FE_001297C0[];
extern void *memset(void *dst, int value, unsigned int size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern unsigned int GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *reader);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *__as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(AglPtlScaleTable **ref,
    AglPtlScaleTable *value);
}

/* Sets up an empty table with one reference. */
static inline AglPtlScaleTable *CreateScaleTable(AglPtlScaleTable *self)
{
    self->refCount = 1;
    self->vtable = _vt$16AglPtlScaleTable;
    self->count = 0;
    self->variance = 0.0f;
    return self;
}

static inline void Release(AglPtlScaleTable *self)
{
    self->refCount--;
}

static inline float Clamp(float v, float lo, float hi)
{
    v = v <? hi;
    v = v >? lo;
    return v;
}

/* Reads the version byte at the start of a chunk. */
static inline unsigned char ReadVersion(CReader *reader)
{
    unsigned char version;

    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    return version;
}

static inline void AddScale(AglPtlScaleTable *self, float scale)
{
    self->scales[self->count++] = scale;
    if (self->count == 1) {
        self->scales[1] = scale;
    }
}

extern "C" int LoadTableScalesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    AglEmitProperties *properties = (AglEmitProperties *)object;
    ScaleTableHeader header;
    unsigned int count;
    unsigned int i;
    float scale;

    memset(&header, 0, sizeof(header));
    ReadVersion(reader);
    Read__Q23IFF7CReaderRfPCc(reader, &header.variance, D_FE_001295B0);
    __as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(&properties->scaleTable,
        CreateScaleTable((AglPtlScaleTable *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglPtlScaleTable), 0, 16)));
    Release(properties->scaleTable);
    properties->scaleTable->variance = Clamp(header.variance, 0.0f, 1.0f);
    count = GetBytesLeftInChunk__CQ23IFF7CReader(reader) / 4;
    for (i = 0; i < count; i++) {
        Read__Q23IFF7CReaderRfPCc(reader, &scale, D_FE_001297C0);
        AddScale(properties->scaleTable, scale);
    }
    return 1;
}
