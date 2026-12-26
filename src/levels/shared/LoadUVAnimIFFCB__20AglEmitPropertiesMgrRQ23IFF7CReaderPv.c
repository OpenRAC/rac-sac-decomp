/* LoadUVAnimIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the texture animation of the particles, if there is one, and narrows
 * their size to the proportions of a single frame.  The first byte is read and
 * never used.  Mode 0 has returned before the animation is set up, but the set-up
 * still tests for it and does nothing.
 */

typedef unsigned int u32;
typedef struct CReader CReader;

typedef struct UVAnimRecord {
    unsigned char mode;                     /* 0x00 */
    float numFrameX;                        /* 0x04 */
    float speed;                            /* 0x08 */
    float variance;                         /* 0x0C */
} UVAnimRecord;

typedef struct AglPtlUVAnim {
    short refCount;                         /* 0x00 */
    const void *vtable;                     /* 0x04 */
    float speed;                            /* 0x08 */
    float frameWidth;                       /* 0x0C */
    float numFrames;                        /* 0x10 */
    unsigned char mode;                     /* 0x14 */
    float field_18;                         /* 0x18 */
    float field_1C;                         /* 0x1C */
    float field_20;                         /* 0x20 */
} AglPtlUVAnim;

typedef struct UVAnimRef {
    AglPtlUVAnim *object;
} UVAnimRef;

typedef struct AVec2 {
    float x, y;
} AVec2;

typedef struct AglEmitProperties {
    char pad_00[0x44];
    AVec2 aspect;                           /* 0x44 */
    char pad_4C[0x1C];
    UVAnimRef uvAnim;                       /* 0x68 */
} AglEmitProperties;

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern UVAnimRef *__as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(UVAnimRef *self, AglPtlUVAnim *object);
extern const char _vt$12AglPtlUVAnim[];
extern const char D_FE_00128978[];
extern const char D_FE_001295C8[];
extern const char D_FE_00128920[];
extern const char D_FE_001295B0[];

static __inline__ AglPtlUVAnim *Construct(AglPtlUVAnim *self)
{
    self->refCount = 1;
    self->vtable = _vt$12AglPtlUVAnim;
    self->speed = 1.0f;
    self->numFrames = 0.0f;
    self->frameWidth = 0.0f;
    self->mode = 0;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = 0.0f;
    return self;
}

/* Hands a new animation over to its owner, which keeps the only reference. */
static __inline__ void Adopt(UVAnimRef *ref, AglPtlUVAnim *anim)
{
    __as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(ref, anim);
    ref->object->refCount--;
}

static __inline__ void CreateUVAnim(UVAnimRef *ref)
{
    Adopt(ref, Construct(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglPtlUVAnim), 0, 16)));
}

static __inline__ void Setup(AglPtlUVAnim *self, unsigned char mode, float numFrames, float speed)
{
    self->frameWidth = 1.0f / numFrames;
    self->mode = mode;
    self->speed = speed;
    self->numFrames = numFrames;
    switch (self->mode) {
    case 0:
        break;
    case 1:
        self->field_18 = self->frameWidth;
        break;
    case 2:
        self->field_18 = self->frameWidth;
        self->field_1C = speed / numFrames;
        break;
    case 3:
        self->field_18 = self->frameWidth;
        self->field_20 = (numFrames - 1.0f) * 2.0f;
        self->field_1C = speed / self->field_20;
        break;
    }
}

static __inline__ void Scale(AVec2 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

int LoadUVAnimIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, AglEmitProperties *properties)
{
    UVAnimRecord record;
    unsigned char unused;
    float longest;

    memset(&record, 0, sizeof(record));
    Read__Q23IFF7CReaderRUcPCc(reader, &unused, 0);
    Read__Q23IFF7CReaderRUcPCc(reader, &record.mode, D_FE_00128978);
    Read__Q23IFF7CReaderRfPCc(reader, &record.numFrameX, D_FE_001295C8);
    Read__Q23IFF7CReaderRfPCc(reader, &record.speed, D_FE_00128920);
    Read__Q23IFF7CReaderRfPCc(reader, &record.variance, D_FE_001295B0);
    if (record.mode == 0) {
        return 1;
    }
    CreateUVAnim(&properties->uvAnim);
    Setup(properties->uvAnim.object, record.mode, record.numFrameX, record.speed);
    properties->aspect.x *= 1.0f / record.numFrameX;
    longest = MAX(properties->aspect.x, properties->aspect.y);
    Scale(&properties->aspect, 1.0f / longest);
    return 1;
}
