/* ANIM_GetBigHeadBoneIndex__FP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the head bone of a character for the big head cheat: tries two lists of
 * known bone names and returns the bone index, or -1 with a warning.
 */

typedef struct ApeHashStr {
    unsigned int hash;                      /* 0x00 */
} ApeHashStr;

typedef struct ApeSkeleton ApeSkeleton;

typedef struct ApeObjVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
    char pad_20[0x18];
    short skeletonDelta;                    /* 0x38 */
    short skeletonIndex;
    ApeSkeleton *(*getSkeleton)(void *self); /* 0x3C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;                       /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                         /* 0x4C */
} Moby;

extern unsigned int D_L01_00254F64;
extern unsigned int D_L01_00254F30[];
extern unsigned int D_L01_00254F28;
extern unsigned int D_L01_00254F10[];
extern const char D_L01_00297FD8[];
extern const char D_L01_00298040[];
extern void Warn__6ApeLogPCce(const char *format, ...);
extern int FindBone__C11ApeSkeletonRC10ApeHashStr(const ApeSkeleton *self, const ApeHashStr *name);

static __inline__ const char *GetName(ApeObj *obj)
{
    return obj->vtbl->getName((char *)obj + obj->vtbl->nameDelta);
}

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *obj)
{
    return obj->vtbl->getSkeleton((char *)obj + obj->vtbl->skeletonDelta);
}

int ANIM_GetBigHeadBoneIndex__FP4Moby(Moby *self)
{
    ApeSkeleton *skeleton;
    ApeHashStr name;
    unsigned int i;
    int bone = -1;

    if (self->object == 0 || GetSkeleton(self->object) == 0) {
        Warn__6ApeLogPCce(D_L01_00297FD8, GetName(self->object));
        return -1;
    }
    skeleton = GetSkeleton(self->object);
    for (i = 0; i < D_L01_00254F64; i++) {
        name.hash = D_L01_00254F30[i];
        bone = FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, &name);
        if (bone != -1) {
            return bone;
        }
    }
    for (i = 0; i < D_L01_00254F28; i++) {
        name.hash = D_L01_00254F10[i];
        bone = FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, &name);
        if (bone != -1) {
            return bone;
        }
    }
    Warn__6ApeLogPCce(D_L01_00298040, GetName(self->object));
    return bone;
}
