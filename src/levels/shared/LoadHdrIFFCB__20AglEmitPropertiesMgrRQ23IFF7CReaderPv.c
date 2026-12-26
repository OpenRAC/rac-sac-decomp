/* LoadHdrIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header chunk of a set of particle emission properties and hands it
 * to the object being loaded.  The variances and the burst timing exist from
 * version 2 on.
 */

typedef unsigned int u32;
typedef struct CReader CReader;

typedef struct EmitHeader {
    float ttl;
    float ttlVar;
    float emitRate;
    u32 emitObjHash;
    unsigned char emitObjType;
    unsigned char renderFlags;
    unsigned char processClass;
    unsigned char alignment;
    float ptlNearZCull;
    float ptlFarZCull;
    float emitFarZCull;
    float emitFarZFadeDist;
    float emitRateVar;
    float burstEmitDelay;
    float burstEmitDelayVar;
    float burstEmitDuration;
    float burstEmitDurationVar;
} EmitHeader;

extern void *memset(void *dst, int value, u32 size);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, u32 *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern void Serialize__17AglEmitPropertiesRQ33IFF14EmitProperties6Header(void *self, const EmitHeader *header);
extern const char D_FE_00129410[];
extern const char D_FE_00129418[];
extern const char D_FE_00129420[];
extern const char D_FE_00129428[];
extern const char D_FE_00129438[];
extern const char D_FE_00129448[];
extern const char D_FE_00129458[];
extern const char D_FE_00129468[];
extern const char D_FE_00129478[];
extern const char D_FE_00129488[];
extern const char D_FE_00129498[];
extern const char D_FE_001294A8[];
extern const char D_FE_001294B8[];
extern const char D_FE_001294D0[];
extern const char D_FE_001294E0[];
extern const char D_FE_001294F0[];
extern const char D_FE_00129508[];
extern const char D_FE_00129520[];

int LoadHdrIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    EmitHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(EmitHeader));
    version = 2;
    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00129410);
    Read__Q23IFF7CReaderRfPCc(reader, &header.ttl, D_FE_00129418);
    Read__Q23IFF7CReaderRfPCc(reader, &header.ttlVar, D_FE_00129420);
    Read__Q23IFF7CReaderRfPCc(reader, &header.emitRate, D_FE_00129428);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.emitObjHash, D_FE_00129438);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.emitObjType, D_FE_00129448);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.renderFlags, D_FE_00129458);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.processClass, D_FE_00129468);
    Read__Q23IFF7CReaderRUcPCc(reader, &header.alignment, D_FE_00129478);
    Read__Q23IFF7CReaderRfPCc(reader, &header.ptlNearZCull, D_FE_00129488);
    Read__Q23IFF7CReaderRfPCc(reader, &header.ptlFarZCull, D_FE_00129498);
    Read__Q23IFF7CReaderRfPCc(reader, &header.emitFarZCull, D_FE_001294A8);
    Read__Q23IFF7CReaderRfPCc(reader, &header.emitFarZFadeDist, D_FE_001294B8);
    if (version >= 2) {
        Read__Q23IFF7CReaderRfPCc(reader, &header.emitRateVar, D_FE_001294D0);
        Read__Q23IFF7CReaderRfPCc(reader, &header.burstEmitDelay, D_FE_001294E0);
        Read__Q23IFF7CReaderRfPCc(reader, &header.burstEmitDelayVar, D_FE_001294F0);
        Read__Q23IFF7CReaderRfPCc(reader, &header.burstEmitDuration, D_FE_00129508);
        Read__Q23IFF7CReaderRfPCc(reader, &header.burstEmitDurationVar, D_FE_00129520);
    }
    Serialize__17AglEmitPropertiesRQ33IFF14EmitProperties6Header(parent, &header);
    return 1;
}
