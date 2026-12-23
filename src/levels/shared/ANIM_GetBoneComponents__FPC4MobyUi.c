/* ANIM_GetBoneComponents__FPC4MobyUi -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the next temporary bone component with the animation channels, compositor
 * and bone of one bone of an object; returns 0 when there is no such bone.
 */

typedef struct ApeAnimChannel ApeAnimChannel;

typedef struct ApeBoneData {
    char pad_00[0x40];
    unsigned int hash;                      /* 0x40 */
} ApeBoneData;

typedef struct ApeBone {
    ApeBoneData *data;                      /* 0x00 */
    char pad_04[0xC];
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short boneCount;               /* 0x2C */
    ApeBone *bones;                         /* 0x30 */
} ApeSkeleton;

typedef struct ApeObjVtbl {
    char pad_00[0x38];
    short skeletonDelta;                    /* 0x38 */
    short skeletonIndex;
    ApeSkeleton *(*getSkeleton)(void *self); /* 0x3C */
} ApeObjVtbl;

typedef struct BoneNodeVtbl {
    char pad_00[0x30];
    short channelDelta;                     /* 0x30 */
    short channelIndex;
    ApeAnimChannel *(*getChannel)(void *self, unsigned int id); /* 0x34 */
} BoneNodeVtbl;

typedef struct BoneNode {
    char pad_00[0x2C];
    BoneNodeVtbl *vtbl;                     /* 0x2C */
} BoneNode;

typedef struct ApeAnimCompositorVtbl {
    char pad_00[0x50];
    short boneNodeDelta;                    /* 0x50 */
    short boneNodeIndex;
    BoneNode *(*getBoneNode)(void *self, unsigned int hash); /* 0x54 */
} ApeAnimCompositorVtbl;

typedef struct ApeAnimCompositor {
    char pad_00[0x24];
    ApeAnimCompositorVtbl *vtbl;            /* 0x24 */
} ApeAnimCompositor;

typedef struct APEGDE_BoneComponent {
    int field_00[15];
} APEGDE_BoneComponent;

/* Pool of temporary components, handed out in turn. */
typedef struct ComponentCursor {
    int index;                              /* 0x00 */
} ComponentCursor;

extern ComponentCursor D_L01_00254F04;
extern APEGDE_BoneComponent D_L01_0031C958[100];

extern void Reset__20APEGDE_BoneComponent(APEGDE_BoneComponent *self);
extern void SetRotChannel__20APEGDE_BoneComponentP14ApeAnimChannel(APEGDE_BoneComponent *self, ApeAnimChannel *channel);
extern void SetPosChannel__20APEGDE_BoneComponentP14ApeAnimChannel(APEGDE_BoneComponent *self, ApeAnimChannel *channel);
extern void SetScaleChannel__20APEGDE_BoneComponentP14ApeAnimChannel(APEGDE_BoneComponent *self, ApeAnimChannel *channel);
extern void SetCompositor__20APEGDE_BoneComponentP17ApeAnimCompositor(APEGDE_BoneComponent *self, ApeAnimCompositor *compositor);
extern void SetBone__20APEGDE_BoneComponentP7ApeBone(APEGDE_BoneComponent *self, ApeBone *bone);

static __inline__ BoneNode *GetBoneNode(ApeAnimCompositor *self, unsigned int hash)
{
    return self->vtbl->getBoneNode((char *)self + self->vtbl->boneNodeDelta, hash);
}

static __inline__ ApeAnimChannel *GetChannel(BoneNode *self, unsigned int id)
{
    return self->vtbl->getChannel((char *)self + self->vtbl->channelDelta, id);
}

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;                       /* 0x0C */
} ApeObj;

typedef struct AnimSub {
    ApeAnimCompositor *compositor;          /* 0x00 */
} AnimSub;

typedef struct Moby {
    char pad_00[0x48];
    AnimSub *sub;                           /* 0x48 */
    ApeObj *object;                         /* 0x4C */
} Moby;

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *obj)
{
    return obj->vtbl->getSkeleton((char *)obj + obj->vtbl->skeletonDelta);
}

APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *self, unsigned int index)
{
    if (self->object != 0) {
        if (++D_L01_00254F04.index == 100) {
            D_L01_00254F04.index = 0;
        }
        if (index < GetSkeleton(self->object)->boneCount) {
            APEGDE_BoneComponent *component;
            ApeBone *bone = &GetSkeleton(self->object)->bones[index];
            BoneNode *node = GetBoneNode(self->sub->compositor, bone->data->hash);

            component = &D_L01_0031C958[D_L01_00254F04.index];
            Reset__20APEGDE_BoneComponent(component);
            SetRotChannel__20APEGDE_BoneComponentP14ApeAnimChannel(component, GetChannel(node, 0x13DB7));
            SetPosChannel__20APEGDE_BoneComponentP14ApeAnimChannel(component, GetChannel(node, 0x13634));
            SetScaleChannel__20APEGDE_BoneComponentP14ApeAnimChannel(component, GetChannel(node, 0x4B1112A));
            SetCompositor__20APEGDE_BoneComponentP17ApeAnimCompositor(component, self->sub->compositor);
            SetBone__20APEGDE_BoneComponentP7ApeBone(component, bone);
            return component;
        }
    }
    return 0;
}
