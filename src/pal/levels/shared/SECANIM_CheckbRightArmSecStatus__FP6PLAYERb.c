/* SECANIM_CheckbRightArmSecStatus__FP6PLAYERb -- 788 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the player's secondary right arm animation up to date: starts the
 * requested or queued animation, moves it to another bone when asked, and
 * turns the arm's animation tree node on or off.
 */

struct ApeAnimTreeNode {
    char pad_00[0xC7];
    unsigned char enabled;          /* 0xC7 */
};

struct ApeLabelEntry {
    unsigned int key;               /* 0x00 */
    struct ApeAnimTreeNode *node;   /* 0x04 */
};

struct ApeLabelMap {
    char pad_00[0x10];
    struct ApeLabelEntry *items;    /* 0x10 */
    char pad_14[0x8];
    int lastIndex;                  /* 0x1C */
};

struct ApeAnimCompositor {
    char pad_00[0x50];
    struct ApeLabelMap labels;      /* 0x50 */
    char pad_70[0x4];
};

struct AnimClip {
    char pad_00[0x8];
    float duration;                 /* 0x08 */
};

struct AnimTrack {
    char pad_00[0x38];
    float time;                     /* 0x38 */
    char pad_3C[0x4];
    struct AnimClip *clip;          /* 0x40 */
};

struct GDE_Animation {
    char pad_00[0x40];
};

struct AnimSet {
    struct GDE_Animation *animations;   /* 0x00 */
};

struct ANIM_Instance {
    char pad_00[0x38];
};

struct AnimHolder {
    struct ApeAnimCompositor *compositor;   /* 0x00 */
    char pad_04[0xC];
    float speed;                    /* 0x10 */
    char pad_14[0x74];
    struct ANIM_Instance instance;  /* 0x88 */
    struct AnimTrack *track;        /* 0xC0 */
    char pad_C4[0x8];
    struct AnimSet *set;            /* 0xCC */
};

struct Moby {
    char pad_00[0x48];
    struct AnimHolder *anim;        /* 0x48 */
};

struct ANIM_Secondary {
    void *unk_00;                   /* 0x00 */
    char pad_04[0x14];
};

struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby;              /* 0x260 */
    char pad_264[0x15C];
    struct ANIM_Secondary armSec;   /* 0x3C0 */
    unsigned int armAnim;           /* 0x3D8 */
    unsigned int armAnimWanted;     /* 0x3DC */
    unsigned int armAnimQueued;     /* 0x3E0 */
    unsigned int armBone;           /* 0x3E4 */
    unsigned int armBoneWanted;     /* 0x3E8 */
    float armStartTime;             /* 0x3EC */
    char pad_3F0[0x4];
    unsigned char armActive;        /* 0x3F4 */
    unsigned char rightArmSecEnabled;   /* 0x3F5 */
};

#define NO_ANIM 0xFFFF

extern unsigned char D_L01_0027DE48;
extern const char D_L01_002B8958[];     /* "Disable arm\n" */
extern const char D_L01_002B8968[];     /* "new anim\n" */
extern const char D_L01_002B8978[];     /* "Normal Update arm\n" */
extern const char D_L01_002B8990[];     /* "Enable arm\n" */

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(struct ApeLabelMap *map, unsigned int *key, int *index);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(struct Moby *moby, struct ANIM_Secondary *sec, unsigned int bone);
extern void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(struct Moby *moby, struct ANIM_Secondary *sec);
extern void ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(struct Moby *moby, struct ANIM_Secondary *sec);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(struct GDE_Animation *animation, struct ANIM_Instance *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(struct Moby *moby, struct ANIM_Secondary *sec, unsigned int anim, float time, float blend);

static __inline__ struct ApeAnimTreeNode *Find(struct ApeLabelMap *map, unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index == -1)
        return 0;
    map->lastIndex = index;
    return map->items[index].node;
}

static __inline__ struct ApeAnimTreeNode *FindLabel(struct ApeAnimCompositor *self, unsigned int id)
{
    unsigned int key = id;

    return Find(&self->labels, &key);
}

static __inline__ float ClipDuration(const struct AnimClip *clip)
{
    return clip->duration;
}

static __inline__ float GetDuration(struct AnimTrack *track)
{
    if (track->clip != 0)
        return ClipDuration(track->clip);
    return 0.0f;
}

void SECANIM_CheckbRightArmSecStatus__FP6PLAYERb(struct PLAYER *self, int restart)
{
    struct ApeAnimTreeNode *node = FindLabel(self->moby->anim->compositor, 2);
    unsigned char enabled = self->rightArmSecEnabled;

    self->rightArmSecEnabled = 0;
    if (!enabled || self->armAnimWanted == NO_ANIM) {
        if (node != 0) {
            node->enabled = 0;
            self->armAnim = self->armAnimWanted;
        }
        if (D_L01_0027DE48)
            Printf__6ApeLogPCce(D_L01_002B8958);
        if (self->armActive && self->armSec.unk_00 != 0) {
            self->armActive = 0;
            self->armAnimQueued = self->armAnimWanted = NO_ANIM;
        }
    } else {
        int snap = restart;
        int changed = 0;

        if (snap || !self->armActive || self->armAnim != self->armAnimWanted || self->armBone != self->armBoneWanted) {
            self->armAnim = self->armAnimWanted;
            changed = 1;
        }
        self->armActive = 1;
        if (!changed && self->armAnimQueued != NO_ANIM) {
            struct AnimHolder *anim = self->moby->anim;

            if (anim->track->time + anim->speed * (1.0f / 25.0f) > GetDuration(anim->track)) {
                self->armAnim = self->armAnimWanted = self->armAnimQueued;
                self->armAnimQueued = NO_ANIM;
                snap = 1;
                changed = 1;
            }
        }
        if (changed) {
            struct AnimHolder *anim;

            if (D_L01_0027DE48)
                Printf__6ApeLogPCce(D_L01_002B8968);
            if (self->armBoneWanted != self->armBone) {
                self->armBone = self->armBoneWanted;
                ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(self->moby, &self->armSec);
                ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(self->moby, &self->armSec, self->armBone);
                ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(self->moby, &self->armSec);
                node = FindLabel(self->moby->anim->compositor, 2);
            }
            anim = self->moby->anim;
            ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(&anim->set->animations[self->armAnim], &anim->instance);
            if (snap)
                ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(self->moby, &self->armSec, self->armAnim, self->armStartTime, 0.2f);
            else
                ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(self->moby, &self->armSec, self->armAnim, self->armStartTime, 0.0f);
            self->armStartTime = 0.0f;
        } else {
            if (D_L01_0027DE48)
                Printf__6ApeLogPCce(D_L01_002B8978);
        }
        if (node != 0) {
            if (D_L01_0027DE48)
                Printf__6ApeLogPCce(D_L01_002B8990);
            node->enabled = 1;
        }
    }
}
