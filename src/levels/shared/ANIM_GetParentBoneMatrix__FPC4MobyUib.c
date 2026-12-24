/* ANIM_GetParentBoneMatrix__FPC4MobyUib -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the matrix of the parent of a bone, in a shared temporary; the identity when the
 * moby has no skeleton or the bone has no parent.
 * The object is tested a second time before the parent is looked up, and the
 * identity is copied again when there is no parent: the retail code does both.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct ApeObj ApeObj;

typedef struct ApeObjVtbl {
    char pad_00[0x38];
    short delta;                /* 0x38 */
    short index;
    int (*hasBones)(void *self); /* 0x3C */
} ApeObjVtbl;

struct ApeObj {
    char pad_00[0x0C];
    ApeObjVtbl *vtbl;           /* 0x0C */
};

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;             /* 0x4C */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern MATRIX4 g_tempBoneMatrixParent;

extern int ANIM_GetParentBoneIndex__FPC4MobyUib(const Moby *moby, unsigned int bone, int raw);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int raw);

static __inline__ int HasBones(ApeObj *object)
{
    return object->vtbl->hasBones((char *)object + object->vtbl->delta);
}

static __inline__ int FindParentBone(const Moby *moby, unsigned int bone, int raw)
{
    if (moby->object != 0)
        return ANIM_GetParentBoneIndex__FPC4MobyUib(moby, bone, raw);
    return -1;
}

const MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int raw)
{
    int parent;

    g_tempBoneMatrixParent = g_identityMatrix;
    if (moby->object != 0 && HasBones(moby->object)) {
        parent = FindParentBone(moby, bone, raw);
        if (parent == -1) {
            g_tempBoneMatrixParent = g_identityMatrix;
            return &g_tempBoneMatrixParent;
        }
        g_tempBoneMatrixParent = *ANIM_GetBoneMatrix__FPC4MobyUib(moby, parent, raw);
    }
    return &g_tempBoneMatrixParent;
}
