/* ANIM_ApplyManipulators__FP10ANIM_Mixerb -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the bones of the active manipulators by their extra rotation; when any
 * bone was touched, refreshes the animation channels and syncs the object.
 */

typedef struct AQuat {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AQuat;

typedef struct ApeBoneDef {
    char pad_00[0x40];
    unsigned int nameHash;          /* 0x40 */
} ApeBoneDef;

typedef struct ApeBone {
    ApeBoneDef *def;                /* 0x00 */
    int unk_04[3];
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned long long flags;       /* 0x28 */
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

typedef struct ApeRotationKey {
    char pad_00[0x0C];
    unsigned char changed;          /* 0x0C */
    unsigned char locked;           /* 0x0D */
    char pad_0E[0x22];
    AQuat rotation;                 /* 0x30 */
} ApeRotationKey;

typedef struct ApeStreamVtbl {
    char pad_00[0x30];
    short castDelta;                /* 0x30 */
    short pad_32;
    ApeRotationKey *(*cast)(void *self, unsigned int typeId);       /* 0x34 */
    char pad_38[0x10];
    short updateDelta;              /* 0x48 */
    short pad_4A;
    void (*update)(void *self);     /* 0x4C */
} ApeStreamVtbl;

struct ApeStream;

typedef struct ApeStreamList {
    struct ApeStream **items;       /* 0x00 */
    unsigned short count;           /* 0x04 */
} ApeStreamList;

typedef struct ApeStream {
    char pad_00[0x10];
    ApeStreamList children;         /* 0x10 */
    char pad_18[0x14];
    ApeStreamVtbl *vtbl;            /* 0x2C */
} ApeStream;

typedef struct ApeAnimVtbl {
    char pad_00[0x40];
    short countDelta;               /* 0x40 */
    short pad_42;
    int (*getNumChannels)(void *self);              /* 0x44 */
    short channelDelta;             /* 0x48 */
    short pad_4A;
    ApeStream *(*getChannel)(void *self, int index);        /* 0x4C */
    short findDelta;                /* 0x50 */
    short pad_52;
    ApeStream *(*findChannel)(void *self, unsigned int boneHash);   /* 0x54 */
} ApeAnimVtbl;

typedef struct ApeAnimCompositor {
    char pad_00[0x24];
    ApeAnimVtbl *vtbl;              /* 0x24 */
    char pad_28[0x48];
    ApeObj *object;                 /* 0x70 */
} ApeAnimCompositor;

typedef struct ANIM_Manipulator {
    unsigned char active;           /* 0x00 */
    char pad_01[0x3];
    int bone;                       /* 0x04 */
    char pad_08[0x0C];
    AQuat rotation;                 /* 0x14 */
    char pad_24[0x0C];
    unsigned int flags;             /* 0x30 */
} ANIM_Manipulator;

typedef struct ANIM_Mixer {
    ApeAnimCompositor *compositor;  /* 0x00 */
    char pad_04[0x12];
    unsigned char numManipulators;  /* 0x16 */
    char pad_17[0x9];
    ANIM_Manipulator *manipulators[1];      /* 0x20 */
} ANIM_Mixer;

extern unsigned char doManip;

extern AQuat __ml__C5AQuatRC5AQuat(const AQuat *self, const AQuat *other);
extern void Dirty__6ApeObj(ApeObj *object);
extern void Sync__6ApeObjbT1(ApeObj *object, int arg1, int arg2);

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

static __inline__ ApeStream *GetChannel(ApeAnimCompositor *self, int index)
{
    return self->vtbl->getChannel((char *)self + self->vtbl->channelDelta, index);
}

static __inline__ ApeStream *FindChannel(ApeAnimCompositor *self, unsigned int boneHash)
{
    return self->vtbl->findChannel((char *)self + self->vtbl->findDelta, boneHash);
}

static __inline__ ApeRotationKey *CastToRotation(ApeStream *self)
{
    return self->vtbl->cast((char *)self + self->vtbl->castDelta, 0x13DB7);
}

static __inline__ void UpdateStream(ApeStream *self)
{
    self->vtbl->update((char *)self + self->vtbl->updateDelta);
}

static __inline__ unsigned int Count(ApeStreamList *self)
{
    return self->count;
}

static __inline__ ApeStream **At(ApeStreamList *self, int index)
{
    return &self->items[index];
}

static __inline__ void SetQuat(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void CopyQuat(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Rotate(AQuat *self, const AQuat *turn)
{
    AQuat product = __ml__C5AQuatRC5AQuat(self, turn);

    CopyQuat(self, &product);
}

void ANIM_ApplyManipulators__FP10ANIM_Mixerb(ANIM_Mixer *mixer, int arg1)
{
    if (mixer->compositor != 0) {
        int changed = 0;
        int i;

        for (i = 0; i < mixer->numManipulators; i++) {
            ANIM_Manipulator *manipulator = mixer->manipulators[i];

            if (manipulator->active) {
                unsigned int hash = GetBone(GetSkeleton(mixer->compositor), manipulator->bone)->def->nameHash;
                ApeSkeleton *skeleton = GetSkeleton(mixer->compositor);
                ApeStream *channel = FindChannel(mixer->compositor, hash);

                if (channel != 0 && (manipulator->flags & 1)) {
                    ApeRotationKey *key = CastToRotation(channel);

                    if (key != 0) {
                        AQuat turn;

                        SetQuat(&turn, manipulator->rotation.x, manipulator->rotation.y,
                                manipulator->rotation.z, manipulator->rotation.w);
                        changed = 1;
                        if (!key->locked) {
                            Rotate(&key->rotation, &turn);
                            key->changed = 1;
                        }
                    }
                }
            }
        }

        if (changed && doManip) {
            int i;

            for (i = 0; i < GetNumChannels(mixer->compositor); i++) {
                ApeStream *channel = GetChannel(mixer->compositor, i);
                unsigned int j;

                UpdateStream(channel);
                for (j = 0; j < Count(&channel->children); j++)
                    UpdateStream(*At(&channel->children, j));
            }
            Dirty__6ApeObj(mixer->compositor->object);
            if (GetSkeleton(mixer->compositor) != 0)
                GetSkeleton(mixer->compositor)->flags |= 1LL << 56;
            Sync__6ApeObjbT1(mixer->compositor->object, 0, 0);
        }
    }
}
