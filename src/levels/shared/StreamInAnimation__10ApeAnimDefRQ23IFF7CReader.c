/* StreamInAnimation__10ApeAnimDefRQ23IFF7CReader -- 1112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads an animation from a file: a first pass over the stream headers gives the size, then
 * the definition, its key streams and all their keys are read into one block.
 */

typedef struct CReader CReader;
typedef struct ApeAnimKeyStream ApeAnimKeyStream;
typedef void (*ApeAnimKeyProc)(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);

struct ApeAnimKeyStream {
    unsigned int type;              /* 0x00 */
    char pad_04[0xC];
    unsigned int numKeys;           /* 0x10 */
    unsigned char *keys;            /* 0x14 */
    ApeAnimKeyProc proc;            /* 0x18 */
};

typedef struct ApeAnimDef {
    unsigned int hash;              /* 0x00 */
    unsigned int numStreams;        /* 0x04 */
    float duration;                 /* 0x08 */
    ApeAnimKeyStream *streams;      /* 0x0C */
} ApeAnimDef;

typedef struct ApeSubKey {
    unsigned short time;            /* 0x00 */
    unsigned short vec[3];          /* 0x02 */
} ApeSubKey;

typedef struct ApeArrayFlags {
    unsigned int pool : 8;
    unsigned int options : 24;
} ApeArrayFlags;

typedef struct ApeUIntArray {
    unsigned int *items;            /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    ApeArrayFlags flags;            /* 0x08 */
    unsigned short elementSize;     /* 0x0C */
    void *allocator;                /* 0x10 */
} ApeUIntArray;

extern void *memset(void *dst, int value, unsigned int size);
extern int Read__Q23IFF7CReaderRUcPCc(CReader *self, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUsPCc(CReader *self, unsigned short *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *self, unsigned int *value, const char *name);
extern void Grow__12ApeArrayBaseUi(ApeUIntArray *self, unsigned int capacity);
extern void Destroy__12ApeArrayBase(ApeUIntArray *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Stream__10ApeAnimDefRQ23IFF7CReader(ApeAnimDef *self, CReader *reader);
extern void Stream__16ApeAnimKeyStreamRQ23IFF7CReader(ApeAnimKeyStream *self, CReader *reader);
extern void StreamKey__16ApeAnimKeyStreamUiRQ23IFF7CReader(ApeAnimKeyStream *self, unsigned int key,
                                                          CReader *reader);
extern void GetKeyFloat__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyVector__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyQuaternion__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyQuaternionCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyProcRotate__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyMatrix__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyVectorCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyVectorCompressedSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyScaleSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(
    ApeAnimKeyStream *stream, unsigned int key, float time, float *out);

static __inline__ void ConstructArray(ApeUIntArray *self)
{
    ApeArrayFlags flags;

    flags.pool = 0;
    flags.options = 0;
    self->flags = flags;
    self->elementSize = 4;
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->allocator = 0;
}

static __inline__ unsigned int *At(ApeUIntArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ ApeAnimKeyStream *GetStream(ApeAnimDef *self, unsigned int index)
{
    return &self->streams[index];
}

static __inline__ void SetType(ApeAnimKeyStream *self, unsigned int type)
{
    self->type = type;
    switch (type) {
    case 0:
        self->proc = GetKeyFloat__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 1:
        self->proc = GetKeyVector__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 2:
        self->proc = GetKeyQuaternion__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 3:
        self->proc = GetKeyQuaternionCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 4:
        self->proc = GetKeyProcRotate__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 5:
        self->proc = GetKeyMatrix__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 6:
        self->proc = GetKeyVectorCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 7:
        self->proc = GetKeyVectorCompressedSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 8:
        self->proc = GetKeyScaleSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    }
}

static __inline__ unsigned int GetKeySize(const ApeAnimKeyStream *self)
{
    unsigned int size = 0;

    switch (self->type) {
    case 2:
        size = 0x14;
        break;
    case 4:
        size = 0x30;
        break;
    case 5:
        size = 0x50;
        break;
    case 1:
    case 6:
        size = 0x10;
        break;
    case 0:
    case 3:
    case 7:
        size = 8;
        break;
    case 8:
        size = 4;
        break;
    }
    return size;
}

ApeAnimDef *StreamInAnimation__10ApeAnimDefRQ23IFF7CReader(CReader *reader)
{
    ApeUIntArray numSubkeyList;
    unsigned char version[4];
    ApeAnimKeyStream stream;
    unsigned int numStreams;
    unsigned int size;
    unsigned char *data;
    ApeAnimDef *anim;

    ConstructArray(&numSubkeyList);
    size = sizeof(ApeAnimDef);
    Read__Q23IFF7CReaderRUcPCc(reader, version, 0);
    Read__Q23IFF7CReaderRUiPCc(reader, &numStreams, "numStreams");
    memset(&stream, 0, sizeof(stream));
    if (numStreams != 0) {
        Grow__12ApeArrayBaseUi(&numSubkeyList, numStreams);
    }
    {
        unsigned int i = 0;

        if (numStreams != 0) {
            do {
                unsigned int type;
                unsigned int numKeys;

                Read__Q23IFF7CReaderRUiPCc(reader, &type, "type");
                size += sizeof(ApeAnimKeyStream);
                Read__Q23IFF7CReaderRUiPCc(reader, &numKeys, "numKeys");
                SetType(&stream, type);
                size += GetKeySize(&stream) * numKeys;
                if (type == 6) {
                    unsigned int numSubkeys;

                    Read__Q23IFF7CReaderRUiPCc(reader, &numSubkeys, "numSubkeys");
                    *At(&numSubkeyList, numSubkeyList.count - 1) = 0;
                }
                i++;
            } while (i < numStreams);
        }
    }

    anim = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    Stream__10ApeAnimDefRQ23IFF7CReader(anim, reader);
    data = (unsigned char *)(anim + 1);
    anim->streams = (ApeAnimKeyStream *)data;
    {
        unsigned int i;

        for (i = 0; i < anim->numStreams; i++) {
            Stream__16ApeAnimKeyStreamRQ23IFF7CReader(GetStream(anim, i), reader);
            data += sizeof(ApeAnimKeyStream);
        }
    }

    {
        unsigned int subIndex = 0;
        unsigned int i;

        for (i = 0; i < anim->numStreams; i++) {
            unsigned int j;

            GetStream(anim, i)->keys = data;
            for (j = 0; j < GetStream(anim, i)->numKeys; j++) {
                StreamKey__16ApeAnimKeyStreamUiRQ23IFF7CReader(GetStream(anim, i), j, reader);
                data += GetKeySize(GetStream(anim, i));
            }
            if (GetStream(anim, i)->type == 6) {
                unsigned int numSubkeys = *At(&numSubkeyList, subIndex);
                unsigned int k;

                for (k = 0; k < numSubkeys; k++) {
                    ApeSubKey *key = (ApeSubKey *)data;

                    Read__Q23IFF7CReaderRUsPCc(reader, &key->time, "m_time");
                    Read__Q23IFF7CReaderRUsPCc(reader, &key->vec[0], "m_vec[0]");
                    Read__Q23IFF7CReaderRUsPCc(reader, &key->vec[1], "m_vec[1]");
                    Read__Q23IFF7CReaderRUsPCc(reader, &key->vec[2], "m_vec[2]");
                    data += sizeof(ApeSubKey);
                }
                subIndex++;
            }
        }
    }
    Destroy__12ApeArrayBase(&numSubkeyList);
    return anim;
}
