/* SetBone__21ApePointMassBonePointP6ApeObjUiRC5AVec3 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds a bone point to a named bone of an object's skeleton: copies the
 * offset vector, looks the bone up by hash, and when it is found points the
 * bone point at that bone's record.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeHashStr {
    unsigned int hash;                  /* 0x00 */
} ApeHashStr;

typedef struct ApeSkeleton {
    unsigned char pad_00[0x30];
    unsigned char *bones;               /* 0x30 */
} ApeSkeleton;

typedef struct ApeBoneSource {
    unsigned char pad_00[0x38];
    short objOffset;                    /* 0x38 */
    void *(*getSkeleton)(void *obj);    /* 0x3C */
} ApeBoneSource;

typedef struct ApeObj {
    unsigned char pad_00[0x0C];
    ApeBoneSource *source;              /* 0x0C */
} ApeObj;

typedef struct ApePointMassBonePoint {
    unsigned char pad_00[0x70];
    ApeObj *obj;                        /* 0x70 */
    int boneIndex;                      /* 0x74 */
    unsigned char pad_78[0x8];
    AVec3 offset;                       /* 0x80 */
    unsigned char *bone;                /* 0x90 */
} ApePointMassBonePoint;

extern int FindBone__C11ApeSkeletonRC10ApeHashStr(const ApeSkeleton *self, const ApeHashStr *name);

void SetBone__21ApePointMassBonePointP6ApeObjUiRC5AVec3(ApePointMassBonePoint *self, ApeObj *obj, unsigned int hash, const AVec3 *offset)
{
    ApeHashStr name;
    ApeSkeleton *skel;
    int idx;

    self->offset = *offset;
    skel = obj->source->getSkeleton((char *)obj + obj->source->objOffset);
    name.hash = hash;
    idx = FindBone__C11ApeSkeletonRC10ApeHashStr(skel, &name);
    self->boneIndex = idx;
    if (idx != -1) {
        skel = obj->source->getSkeleton((char *)obj + obj->source->objOffset);
        self->bone = skel->bones + self->boneIndex * 16;
    }
    self->obj = obj;
}
