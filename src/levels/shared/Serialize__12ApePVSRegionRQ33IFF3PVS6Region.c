/* Serialize__12ApePVSRegionRQ33IFF3PVS6Region -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the region from its file header and creates its light set, whose number is
 * the one behind the underscore of the region name.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x, y, z, w;
    } v;
    u128 q;
} AVec3;

typedef struct ApeAABox {
    AVec3 min;                              /* 0x00 */
    AVec3 max;                              /* 0x10 */
} ApeAABox;

typedef struct ApePVSRegion {
    unsigned char regionID;                 /* 0x00 */
    unsigned char regionSet;                /* 0x01 */
    u32 visRegionsMask;                     /* 0x04 */
    ApeAABox box;                           /* 0x10 */
    char name[32];                          /* 0x30 */
    u32 nameHash;                           /* 0x50 */
    struct ApeLightSet *lightSet;           /* 0x54 */
} ApePVSRegion;

typedef struct Float3 {
    float x, y, z;
} Float3;

typedef struct Float4 {
    float x, y, z, w;
} Float4;

/* A region as the file stores it. */
typedef struct RegionHeader {
    unsigned char regionID;                 /* 0x00 */
    u32 visRegionsMask;                     /* 0x04 */
    Float3 minPoint;                        /* 0x08 */
    Float3 maxPoint;                        /* 0x14 */
    Float4 rotation;                        /* 0x20 */
    char name[31];                          /* 0x30 */
    u32 nameHash;                           /* 0x50 */
} RegionHeader;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct ApeLightSet {
    char pad_00[0x10];
    ApeAABox box;                           /* 0x10 */
    u32 nameHash;                           /* 0x30 */
    const char *name;                       /* 0x34 */
    char pad_38[0x14];
    unsigned char index;                    /* 0x4C */
} ApeLightSet;

extern const AMtx _9AMtxConst$IDENTITY;
extern void SetRegionID__12ApePVSRegionUc(ApePVSRegion *self, unsigned char id);
extern void SetVolume__12ApePVSRegionRC8ApeAABoxRC4AMtx(ApePVSRegion *self, const ApeAABox *box, const AMtx *mtx);
extern void SetName__12ApePVSRegionPCc(ApePVSRegion *self, const char *name);
extern ApeLightSet *Create__14ApeLightSetMgr(void);
extern char *Strchr__9ApeStringPCci(const char *text, int c);
extern int StrToInt__9ApeStringPCcUi(const char *text, unsigned int base);

static __inline__ void SetVec3(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void FromFloat3(AVec3 *v, const Float3 *f)
{
    SetVec3(v, f->x, f->y, f->z);
}

static __inline__ void CopyVec3(AVec3 *dst, const AVec3 *src)
{
    dst->q = src->q;
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    CopyVec3(&dst->row[0], &src->row[0]);
    CopyVec3(&dst->row[1], &src->row[1]);
    CopyVec3(&dst->row[2], &src->row[2]);
    CopyVec3(&dst->row[3], &src->row[3]);
}

static __inline__ u32 GetNameHash(const ApePVSRegion *self)
{
    return self->nameHash;
}

static __inline__ void SetBox(ApeAABox *box, const AVec3 *min, const AVec3 *max)
{
    CopyVec3(&box->min, min);
    CopyVec3(&box->max, max);
}

void Serialize__12ApePVSRegionRQ33IFF3PVS6Region(ApePVSRegion *self, const RegionHeader *header)
{
    ApeAABox box;
    AVec3 min, max;
    AMtx mtx;
    const char *number;

    SetRegionID__12ApePVSRegionUc(self, header->regionID);
    self->visRegionsMask = header->visRegionsMask;
    FromFloat3(&min, &header->minPoint);
    FromFloat3(&max, &header->maxPoint);
    SetBox(&box, &min, &max);
    CopyMtx(&mtx, &_9AMtxConst$IDENTITY);
    SetVolume__12ApePVSRegionRC8ApeAABoxRC4AMtx(self, &box, &mtx);
    SetName__12ApePVSRegionPCc(self, header->name);
    self->nameHash = header->nameHash;
    self->lightSet = Create__14ApeLightSetMgr();
    SetBox(&self->lightSet->box, &box.min, &box.max);
    self->lightSet->nameHash = GetNameHash(self);
    self->lightSet->name = self->name;
    number = Strchr__9ApeStringPCci(self->name, '_');
    if (number != 0)
        self->lightSet->index = StrToInt__9ApeStringPCcUi(number + 1, 10);
}
