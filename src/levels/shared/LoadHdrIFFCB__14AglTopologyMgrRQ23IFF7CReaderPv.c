/* LoadHdrIFFCB__14AglTopologyMgrRQ23IFF7CReaderPv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the topology header: reads the bounding sphere and the
 * name hash from the reader and stores them in the topology being loaded.
 */

struct CReader;

struct IFFFloat3 {
    float x, y, z;                  /* 0x00 */
};

struct TopologyHeader {
    struct IFFFloat3 center;        /* 0x00 */
    float radius;                   /* 0x0C */
    unsigned int hash;              /* 0x10 */
};

typedef struct AVec3 {
    float x, y, z;
} __attribute__((aligned(16))) AVec3;

typedef struct Sphere {
    float x, y, z;                  /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct AglTopology {
    char pad_000[0x120];
    Sphere sphere;                  /* 0x120 */
    unsigned int nameHash;          /* 0x130 */
} AglTopology;

extern const char D_FE_00129228[];
extern const char D_FE_00129230[];
extern const char D_FE_00129238[];
extern void *memset(void *s, int c, unsigned int n);
extern void Read__Q23IFF7CReaderRUcPCc(struct CReader *self, unsigned char *value, const char *label);
extern int Read__Q23IFF7CReaderRUiPCc(struct CReader *self, unsigned int *value, const char *label);
extern int Read__Q23IFF7CReaderRfPCc(struct CReader *self, float *value, const char *label);
extern int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *self, struct IFFFloat3 *value, const char *label);
extern AglTopology *ApeBaseObjCast__H1Z11AglTopology_Pv15ApeEBaseObjType_PX01(void *object, int type);

static __inline__ void SetVec3(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetSphere(Sphere *sphere, const struct TopologyHeader *header)
{
    AVec3 center;

    SetVec3(&center, header->center.x, header->center.y, header->center.z);
    sphere->x = center.x;
    sphere->y = center.y;
    sphere->z = center.z;
    sphere->radius = header->radius;
}

int LoadHdrIFFCB__14AglTopologyMgrRQ23IFF7CReaderPv(struct CReader *reader, void *object)
{
    struct TopologyHeader header;
    unsigned char version;
    AglTopology *topology;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &header.center, D_FE_00129228);
    Read__Q23IFF7CReaderRfPCc(reader, &header.radius, D_FE_00129230);
    Read__Q23IFF7CReaderRUiPCc(reader, &header.hash, D_FE_00129238);
    topology = ApeBaseObjCast__H1Z11AglTopology_Pv15ApeEBaseObjType_PX01(object, 3);
    SetSphere(&topology->sphere, &header);
    topology->nameHash = header.hash;
    return 1;
}
