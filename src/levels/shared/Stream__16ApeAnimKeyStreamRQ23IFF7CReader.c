/* Stream__16ApeAnimKeyStreamRQ23IFF7CReader -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header of a key stream and chooses the function that evaluates its keys.
 */

typedef struct ApeAnimKeyStream ApeAnimKeyStream;
typedef void (*GetKeyFunction)(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);

struct ApeAnimKeyStream {
    unsigned int type;
    unsigned int objectHash;
    unsigned int partHash;
    unsigned int semanticHash;
    unsigned int numKeys;
    void *keys;
    GetKeyFunction getKey;
};

struct CReader;
extern const char D_FE_0012E5A0[];
extern const char D_FE_0012E5A8[];
extern const char D_FE_0012E5B8[];
extern const char D_FE_0012E5C8[];
extern const char D_FE_0012E5D8[];
extern void Read__Q23IFF7CReaderRUiPCc(struct CReader *reader, unsigned int *value, const char *name);
extern void GetKeyFloat__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyVector__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyQuaternion__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyQuaternionCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyProcRotate__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyMatrix__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyVectorCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyVectorCompressedSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);
extern void GetKeyScaleSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key, float time, float *out);

void Stream__16ApeAnimKeyStreamRQ23IFF7CReader(ApeAnimKeyStream *self, struct CReader *reader)
{
    Read__Q23IFF7CReaderRUiPCc(reader, &self->type, D_FE_0012E5A0);
    Read__Q23IFF7CReaderRUiPCc(reader, &self->objectHash, D_FE_0012E5A8);
    Read__Q23IFF7CReaderRUiPCc(reader, &self->partHash, D_FE_0012E5B8);
    Read__Q23IFF7CReaderRUiPCc(reader, &self->semanticHash, D_FE_0012E5C8);
    Read__Q23IFF7CReaderRUiPCc(reader, &self->numKeys, D_FE_0012E5D8);
    switch (self->type) {
    case 0:
        self->getKey = GetKeyFloat__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 1:
        self->getKey = GetKeyVector__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 2:
        self->getKey = GetKeyQuaternion__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 3:
        self->getKey = GetKeyQuaternionCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 4:
        self->getKey = GetKeyProcRotate__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 5:
        self->getKey = GetKeyMatrix__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 6:
        self->getKey = GetKeyVectorCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 7:
        self->getKey = GetKeyVectorCompressedSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    case 8:
        self->getKey = GetKeyScaleSmall__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf;
        break;
    }
}
