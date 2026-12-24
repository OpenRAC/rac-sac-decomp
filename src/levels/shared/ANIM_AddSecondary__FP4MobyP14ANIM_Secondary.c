/* ANIM_AddSecondary__FP4MobyP14ANIM_Secondary -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a compositor for a secondary animation, hangs it under label 2 of the
 * moby's own compositor, and clears every channel whose bone does not descend
 * from the root bone of the secondary animation.
 * The bone entry of each channel is looked up and copied but never read: the
 * retail code makes the same calls and the same copy.
 */

typedef struct ApeHashStr {
    unsigned int hash;              /* 0x00 */
    int unk_04;                     /* 0x04 */
} ApeHashStr;

typedef struct ApeBoneDef {
    char pad_00[0x40];
    unsigned int nameHash;          /* 0x40 */
    char pad_44[0x20];
    short parent;                   /* 0x64 */
} ApeBoneDef;

typedef struct ApeBone {
    ApeBoneDef *def;                /* 0x00 */
    int unk_04[3];
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x30];
    ApeBone *bones;                 /* 0x30 */
} ApeSkeleton;

typedef struct ApeObjVtbl {
    char pad_00[0x38];
    short skeletonDelta;            /* 0x38 */
    short pad_3A;
    ApeSkeleton *(*getSkeleton)(void *self);        /* 0x3C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0x0C];
    ApeObjVtbl *vtbl;               /* 0x0C */
} ApeObj;

typedef struct ApeChannel {
    char pad_00[0x24];
    unsigned int boneHash;          /* 0x24 */
} ApeChannel;

typedef struct ApeAnimVtbl {
    char pad_00[0x40];
    short countDelta;               /* 0x40 */
    short pad_42;
    int (*getNumChannels)(void *self);              /* 0x44 */
    short channelDelta;             /* 0x48 */
    short pad_4A;
    ApeChannel *(*getChannel)(void *self, int index);       /* 0x4C */
} ApeAnimVtbl;

typedef struct ApeAnimCompositor {
    unsigned int label;             /* 0x00 */
    char pad_04[0x20];
    ApeAnimVtbl *vtbl;              /* 0x24 */
    char pad_28[0x28];
    char labels[0x20];              /* 0x50 */
    ApeObj *object;                 /* 0x70 */
    char pad_74[0x38];
    char nodes[0x10];               /* 0xAC */
} ApeAnimCompositor;

typedef struct ANIM_Mixer {
    ApeAnimCompositor *compositor;  /* 0x00 */
} ANIM_Mixer;

typedef struct ANIM_Secondary {
    char pad_00[0x10];
    unsigned char rootBone;         /* 0x10 */
} ANIM_Secondary;

typedef struct Moby {
    char pad_00[0x48];
    ANIM_Mixer *mixer;              /* 0x48 */
} Moby;

extern ApeAnimCompositor *CreateAnimCompositor__17ApeAnimCompositor(ApeAnimCompositor *self);
extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(void *list, ApeAnimCompositor *const *elem);
extern void RemoveLabel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(void *map, const unsigned int *key, ApeAnimCompositor *node);
extern int FindBone__C11ApeSkeletonRC10ApeHashStr(const ApeSkeleton *self, const ApeHashStr *name);
extern void ClearChannel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int boneHash);
extern void RemoveEmptyChannels__17ApeAnimCompositor(ApeAnimCompositor *self);

static __inline__ void AddNode(ApeAnimCompositor *self, ApeAnimCompositor *node)
{
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(self->nodes, &node);
}

static __inline__ void AddLabel(ApeAnimCompositor *self, unsigned int label, ApeAnimCompositor *node)
{
    RemoveLabel__17ApeAnimCompositorUi(self, label);
    Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(self->labels, &label, node);
    node->label = label;
}

static __inline__ ApeSkeleton *GetSkeleton(ApeAnimCompositor *self)
{
    ApeObj *object = self->object;

    return object->vtbl->getSkeleton((char *)object + object->vtbl->skeletonDelta);
}

static __inline__ ApeBone *GetBone(ApeSkeleton *self, int index)
{
    return &self->bones[index];
}

static __inline__ int GetNumChannels(ApeAnimCompositor *self)
{
    return self->vtbl->getNumChannels((char *)self + self->vtbl->countDelta);
}

static __inline__ ApeChannel *GetChannel(ApeAnimCompositor *self, int index)
{
    return self->vtbl->getChannel((char *)self + self->vtbl->channelDelta, index);
}

void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(Moby *moby, ANIM_Secondary *secondary)
{
    ApeAnimCompositor *compositor;
    ApeHashStr name;
    ApeSkeleton *skeleton;
    unsigned int rootHash;
    int rootBone;
    int i;

    compositor = CreateAnimCompositor__17ApeAnimCompositor(moby->mixer->compositor);
    AddNode(moby->mixer->compositor, compositor);
    AddLabel(moby->mixer->compositor, 2, compositor);

    rootHash = GetBone(GetSkeleton(moby->mixer->compositor), secondary->rootBone)->def->nameHash;
    skeleton = GetSkeleton(moby->mixer->compositor);
    name.hash = rootHash;
    rootBone = FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, &name);

    for (i = 0; i < GetNumChannels(compositor); i++) {
        long found = 1;
        unsigned int hash = GetChannel(compositor, i)->boneHash;
        int bone;
        ApeSkeleton *pose;
        ApeBone info;

        skeleton = GetSkeleton(moby->mixer->compositor);
        name.hash = hash;
        bone = FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, &name);
        if (hash != rootHash)
            found = 0;
        pose = GetSkeleton(moby->mixer->compositor);
        skeleton = GetSkeleton(moby->mixer->compositor);
        name.hash = hash;
        info = *GetBone(pose, FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, &name));

        while (!found) {
            if (bone == rootBone) {
                found = 1;
                break;
            }
            if (bone == -1)
                break;
            bone = GetBone(GetSkeleton(moby->mixer->compositor), bone)->def->parent;
        }
        if (!found)
            ClearChannel__17ApeAnimCompositorUi(compositor, hash);
    }
    RemoveEmptyChannels__17ApeAnimCompositor(compositor);
}
