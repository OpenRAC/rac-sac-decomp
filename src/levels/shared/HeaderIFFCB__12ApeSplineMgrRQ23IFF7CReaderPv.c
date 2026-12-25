/* HeaderIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for the spline header: reads the name, the flags and
 * the point count, then allocates the cleared point array. A looped spline
 * gets one more point. The leading byte of the chunk is read but not used.
 * The results of the read calls, of the string copy and of the two memset calls
 * are not used.
 */

struct CReader;

typedef struct AVec3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec3;

typedef struct ApeSplinePoint {
    AVec3 position;             /* 0x00 */
    AVec3 control1;             /* 0x10 */
    AVec3 control2;             /* 0x20 */
    char pad_30[0x10];
} ApeSplinePoint;

typedef struct ApeSpline {
    char name[0x20];            /* 0x00 */
    unsigned int looped : 1;    /* 0x20 */
    unsigned short numPoints;   /* 0x22 */
    ApeSplinePoint *points;     /* 0x24 */
    char pad_28[0xC];
} ApeSpline;

typedef struct SplineHeader {
    char name[32];              /* 0x00 */
    unsigned short flags;       /* 0x20 */
    unsigned short numPoints;   /* 0x22 */
} SplineHeader;

extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int Read__Q23IFF7CReaderRUcPCc(struct CReader *reader, unsigned char *value, const char *name);
extern unsigned int Read__Q23IFF7CReaderRUsPCc(struct CReader *reader, unsigned short *value, const char *name);
extern unsigned int Read__Q23IFF7CReaderRA31_cPCc(struct CReader *reader, char (*value)[32], const char *name);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern const char D_FE_00130378[];
extern const char D_FE_00130588[];
extern const char D_FE_00130590[];

int HeaderIFFCB__12ApeSplineMgrRQ23IFF7CReaderPv(struct CReader *reader, void *object)
{
    ApeSpline *spline = (ApeSpline *)object;
    SplineHeader header;
    unsigned char version;

    memset(&header, 0, sizeof(header));
    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    Read__Q23IFF7CReaderRA31_cPCc(reader, &header.name, D_FE_00130588);
    Read__Q23IFF7CReaderRUsPCc(reader, &header.flags, D_FE_00130378);
    Read__Q23IFF7CReaderRUsPCc(reader, &header.numPoints, D_FE_00130590);
    Strncpy__9ApeStringPcPCci(spline->name, header.name, sizeof(header.name) - 1);
    spline->numPoints = header.numPoints;
    spline->looped = header.flags & 1;
    if (spline->numPoints != 0) {
        unsigned int size;

        if (spline->looped) {
            spline->numPoints++;
        }
        size = spline->numPoints * sizeof(ApeSplinePoint);
        spline->points = (ApeSplinePoint *)_Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
        memset(spline->points, 0, size);
    }
    return 1;
}
