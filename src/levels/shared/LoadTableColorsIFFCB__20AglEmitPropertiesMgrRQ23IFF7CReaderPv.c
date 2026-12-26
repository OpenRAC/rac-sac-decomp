/* LoadTableColorsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the table of particle colours over the lifetime and the fade times.
 * An empty table becomes white, and a table with one entry repeats it.  The
 * empty countdown is the construction of the colour array, whose elements have
 * an empty constructor.
 */

typedef unsigned int u32;
typedef struct CReader CReader;

typedef struct ColorRecord {
    float fadeIn;                           /* 0x00 */
    float fadeOut;                          /* 0x04 */
} ColorRecord;

typedef struct IFFRGBA {
    unsigned char r, g, b, a;
} IFFRGBA;

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AglPtlColorTable {
    short refCount;                         /* 0x000 */
    const void *vtable;                     /* 0x004 */
    u32 count;                              /* 0x008 */
    float fadeInRate;                       /* 0x00C */
    float fadeOutRate;                      /* 0x010 */
    char pad_14[0xC];
    AVec4 color[16];                        /* 0x020 */
} AglPtlColorTable;

typedef struct ColorTableRef {
    AglPtlColorTable *object;
} ColorTableRef;

typedef struct AglEmitProperties {
    char pad_00[0x4];
    float ttl;                              /* 0x04 */
    char pad_08[0x50];
    ColorTableRef colorTable;               /* 0x58 */
} AglEmitProperties;

extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern int Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(CReader *reader, IFFRGBA *value, const char *name);
extern u32 GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *reader);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ColorTableRef *__as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(ColorTableRef *self, AglPtlColorTable *object);
extern void SetFadeInTime__16AglPtlColorTableff(AglPtlColorTable *self, float ttl, float time);
extern void SetFadeOutTime__16AglPtlColorTableff(AglPtlColorTable *self, float ttl, float time);
extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern AVec4 AsVec4__C7ApeRGBA(const ApeRGBA *self);
extern const ApeRGBA _12ApeRGBAConst$WHITE;
extern const char _vt$16AglPtlColorTable[];
extern const char D_FE_00129590[];
extern const char D_FE_001295A0[];
extern const char D_FE_001297B8[];

static __inline__ void ConstructColors(void)
{
    int i;

    for (i = 15; i != -1; i--) {
    }
}

static __inline__ AglPtlColorTable *Construct(AglPtlColorTable *self)
{
    self->refCount = 1;
    self->vtable = _vt$16AglPtlColorTable;
    ConstructColors();
    self->count = 0;
    SetFadeInTime__16AglPtlColorTableff(self, 0.0f, 0.0f);
    SetFadeOutTime__16AglPtlColorTableff(self, 0.0f, 0.0f);
    return self;
}

/* Hands a new table over to its owner, which keeps the only reference. */
static __inline__ void Adopt(ColorTableRef *ref, AglPtlColorTable *table)
{
    __as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(ref, table);
}

static __inline__ void SetFadeInTime(AglPtlColorTable *self, float ttl, float time)
{
    self->fadeInRate = time > 0.00001f ? ttl / time : 1e8f;
}

static __inline__ void SetFadeOutTime(AglPtlColorTable *self, float ttl, float time)
{
    if (time > 0.00001f) {
        self->fadeOutRate = ttl / time;
    } else {
        self->fadeOutRate = 1e8f;
    }
}

static __inline__ void CopyVec4(AVec4 *out, const AVec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetColor(AglPtlColorTable *self, u32 index, const ApeRGBA *color)
{
    AVec4 value = AsVec4__C7ApeRGBA(color);

    CopyVec4(&self->color[index], &value);
}

/* Appends a colour; the first one is stored twice, so that there are always two to blend. */
#define ADD_COLOR(table, color)                             \
    {                                                    \
        AglPtlColorTable *t = (table);                      \
                                                            \
        SetColor(t, t->count++, color);                     \
        if (t->count == 1) {                                \
            SetColor(t, 1, color);                          \
        }                                                   \
    }

static __inline__ void AddIFFColor(AglPtlColorTable *self, const IFFRGBA *value)
{
    ApeRGBA color;

    Set__7ApeRGBAUcUcUcUc(&color, value->r, value->g, value->b, value->a);
    ADD_COLOR(self, &color)
}

int LoadTableColorsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, AglEmitProperties *properties)
{
    ColorRecord record;
    ColorTableRef *table = &properties->colorTable;
    u32 count;

    Read__Q23IFF7CReaderRfPCc(reader, &record.fadeIn, D_FE_00129590);
    Read__Q23IFF7CReaderRfPCc(reader, &record.fadeOut, D_FE_001295A0);
    Adopt(table, Construct(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglPtlColorTable), 0, 16)));
    properties->colorTable.object->refCount--;
    SetFadeInTime(properties->colorTable.object, properties->ttl, record.fadeIn);
    SetFadeOutTime(properties->colorTable.object, properties->ttl, record.fadeOut);
    count = GetBytesLeftInChunk__CQ23IFF7CReader(reader) / 4;
    if (count == 0) {
        ADD_COLOR(properties->colorTable.object, &_12ApeRGBAConst$WHITE)
        ADD_COLOR(properties->colorTable.object, &_12ApeRGBAConst$WHITE)
    } else {
        u32 i;

        for (i = 0; i < count; i++) {
            IFFRGBA value;

            Read__Q23IFF7CReaderRQ23IFF4RGBAPCc(reader, &value, D_FE_001297B8);
            AddIFFColor(properties->colorTable.object, &value);
        }
    }
    return 1;
}
