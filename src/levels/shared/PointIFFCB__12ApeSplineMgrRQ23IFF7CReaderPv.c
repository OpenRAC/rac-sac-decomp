/* PointIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the spline points: reads the position and the two
 * control points of each, and repeats the first point at the end of a looped
 * spline. Warns when the chunk and the header disagree on the point count.
 * The w component of the vectors is copied without having been set.
 * The results of the read calls and of the memset call are not used.
 */

struct CReader;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x;                /* 0x00 */
        float y;                /* 0x04 */
        float z;                /* 0x08 */
        float w;                /* 0x0C */
    } f;
    u128 quad;                  /* 0x00 */
} AVec3;

typedef struct ApeSplinePoint {
    AVec3 position;             /* 0x00 */
    AVec3 control1;             /* 0x10 */
    AVec3 control2;             /* 0x20 */
    char pad_30[0x10];
} ApeSplinePoint;

typedef struct ApeSpline {
    char name[0x20];            /* 0x00 */
    union {
        unsigned int flags;     /* 0x20, bit 0: looped */
        struct {
            unsigned short lowFlags;    /* 0x20 */
            unsigned short numPoints;   /* 0x22 */
        } half;
    } info;
    ApeSplinePoint *points;     /* 0x24 */
    char pad_28[0xC];
} ApeSpline;

typedef struct Float3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} Float3;

typedef struct SplinePointRecord {
    Float3 position;            /* 0x00 */
    Float3 control1;            /* 0x0C */
    Float3 control2;            /* 0x18 */
} SplinePointRecord;

extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const struct CReader *self);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern unsigned int Read__Q23IFF7CReaderRQ23IFF6Float3PCc(struct CReader *reader, Float3 *value, const char *name);
extern const char D_FE_001305A0[];
extern const char D_FE_001305B0[];
extern const char D_FE_001305C0[];
extern const char D_FE_00130650[];

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    AVec3 v;

    v.f.x = x;
    v.f.y = y;
    v.f.z = z;
    out->quad = v.quad;
}

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

int PointIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv(struct CReader *reader, void *object)
{
    ApeSpline *spline = (ApeSpline *)object;
    SplinePointRecord record;
    ApeSplinePoint *point;
    unsigned int numRead;
    unsigned int count;
    unsigned int i;

    memset(&record, 0, sizeof(record));
    numRead = GetChunkSize__CQ23IFF7CReader(reader) / sizeof(SplinePointRecord);
    count = numRead;
    if (!(spline->info.flags & 1) ? spline->info.half.numPoints != count : spline->info.half.numPoints - 1 != count) {
        Warn__6ApeLogPCce(D_FE_00130650);
        count = Min(numRead, spline->info.half.numPoints);
        spline->info.half.numPoints = count + (spline->info.flags & 1);
    }
    point = spline->points;
    for (i = 0; i < count; i++) {
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &record.position, D_FE_001305A0);
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &record.control1, D_FE_001305B0);
        Read__Q23IFF7CReaderRQ23IFF6Float3PCc(reader, &record.control2, D_FE_001305C0);
        SetVector(&point->position, record.position.x, record.position.y, record.position.z);
        SetVector(&point->control1, record.control1.x, record.control1.y, record.control1.z);
        SetVector(&point->control2, record.control2.x, record.control2.y, record.control2.z);
        point++;
    }
    if (spline->info.flags & 1) {
        point->position.quad = spline->points->position.quad;
        point->control1.quad = spline->points->control1.quad;
        point->control2.quad = spline->points->control2.quad;
    }
    return 1;
}
