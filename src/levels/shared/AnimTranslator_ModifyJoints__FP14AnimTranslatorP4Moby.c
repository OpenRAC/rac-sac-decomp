/* AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby -- 1384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the movement out of the root bone of an animated object: at the start of an animation it
 * reads where the position track of the bone begins and how far it goes, and each frame it puts
 * the bone back at the start and keeps the difference as the movement of this frame.
 *
 * As in the retail code, the case for state 1 tests the state again, because the case for state 2
 * runs on into it, and a vector that is always zero is added to the movement.
 *
 * Note: at the end the function works out whether the movement is larger than half a unit to the
 * side and up, and nobody reads the answer. The two comparisons of the first direction are still
 * in the retail code. Those of the second direction are gone; their trace: the limit of the first
 * comparison is needed again later, which decides the three registers of the copy of the position
 * just before. Which value the second half compares is not visible.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct AnimTrack AnimTrack;
struct AnimTrack {
    int field_00;
    int field_04;
    int hash;                       /* 0x08 */
    int type;                       /* 0x0C */
    int keyCount;                   /* 0x10 */
    int field_14;
    int (*sample)(AnimTrack *self, float time, int key, VEC3 *out); /* 0x18 */
};

typedef struct AnimData {
    int field_00;
    unsigned int trackCount;        /* 0x04 */
    float length;                   /* 0x08 */
    AnimTrack *tracks;              /* 0x0C */
} AnimData;

typedef struct AnimNode {
    char pad_00[0x2C];
    int loopCount;                  /* 0x2C */
    char pad_30[0x10];
    AnimData *data;                 /* 0x40 */
} AnimNode;

typedef struct AnimState {
    char pad_00[0xBC];
    AnimNode *current;              /* 0xBC */
} AnimState;

typedef struct GeomInstance {
    char pad_00[0xC];
    const VMethod *vtbl;            /* 0x0C */
} GeomInstance;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;                /* 0x48 */
    GeomInstance *geom;             /* 0x4C */
} Moby;

typedef struct BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                       /* 0x14 */
} BoneComponent;

typedef struct AnimTranslator {
    VEC3 last;                      /* 0x00 */
    VEC3 start;                     /* 0x0C */
    VEC3 translation;               /* 0x18 */
    char pad_24[0x18];
    int loop;                       /* 0x3C */
    AnimNode *node;                 /* 0x40 */
    unsigned char restarted;        /* 0x44 */
    unsigned char modified;         /* 0x45 */
    char pad_46[2];
    VEC3 end;                       /* 0x48 */
    char pad_54[0xC];
    unsigned char active;           /* 0x60 */
    unsigned char axes;             /* 0x61 */
} AnimTranslator;

#define TRACK_POSITION 0x13634

extern BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern int GetHash__20APEGDE_BoneComponent(BoneComponent *self);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(BoneComponent *self, VEC3 *pos);
extern int MOBY_AnimIsLooping__FPC4Moby(const Moby *moby);

static __inline__ void ZeroVec3(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ AnimNode *GetNode(const Moby *moby)
{
    return moby->anim->current;
}

static __inline__ AnimData *GetData(const Moby *moby)
{
    return moby->anim->current->data;
}

static __inline__ AnimTrack *GetTrack(const Moby *moby, unsigned int i)
{
    return &moby->anim->current->data->tracks[i];
}

static __inline__ int IsHash(int hash, BoneComponent *bone)
{
    return hash == GetHash__20APEGDE_BoneComponent(bone);
}

/* Copies the directions that this translator handles. */
#define COPY_AXES(out, in)      \
    if (self->axes & 1)         \
        (out).x = (in).x;       \
    if (self->axes & 2)         \
        (out).y = (in).y;       \
    if (self->axes & 4)         \
        (out).z = (in).z

void AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(AnimTranslator *self, Moby *moby)
{
    VEC3 pos;

    switch (self->active) {
    case 2: {
        BoneComponent *bone;
        unsigned int i;

        ZeroVec3(&self->translation);
        ZeroVec3(&self->start);
        ZeroVec3(&self->end);
        bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
        for (i = 0; i < GetData(moby)->trackCount; i++) {
            AnimTrack *track = GetTrack(moby, i);

            if (track->type == TRACK_POSITION && IsHash(track->hash, bone)) {
                track->sample(track, 0.0f, 0, &pos);
                COPY_AXES(self->start, pos);
                track->sample(track, GetData(moby)->length, track->keyCount, &pos);
                COPY_AXES(self->end, pos);
                break;
            }
        }
        CopyVec3(&self->last, &self->start);
        self->active = 3;
        self->restarted = 1;
    }
    case 1:
        if (self->active == 1) {
            BoneComponent *bone;
            unsigned int i;

            ZeroVec3(&self->translation);
            ZeroVec3(&self->start);
            CopyVec3(&self->last, &self->start);
            ZeroVec3(&self->end);
            self->active = 3;
            bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
            for (i = 0; i < GetData(moby)->trackCount; i++) {
                AnimTrack *track = GetTrack(moby, i);

                if (track->type == TRACK_POSITION && IsHash(track->hash, bone)) {
                    track->sample(track, GetData(moby)->length, track->keyCount, &pos);
                    COPY_AXES(self->end, pos);
                    break;
                }
            }
            self->restarted = 0;
        }
    case 3:
        if (moby->geom != 0 && moby->geom->vtbl[7].func((char *)moby->geom + moby->geom->vtbl[7].delta) && !self->modified) {
            VEC3 extra;
            BoneComponent *bone;
            int far;

            ZeroVec3(&extra);
            if (MOBY_AnimIsLooping__FPC4Moby(moby) && self->loop < GetNode(moby)->loopCount && GetNode(moby) == self->node) {
                CopyVec3(&self->last, &self->start);
                self->loop = GetNode(moby)->loopCount;
            }
            if (self->node != GetNode(moby)) {
                self->node = GetNode(moby);
                self->loop = 0;
            }
            bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
            if (self->axes & 1) {
                pos.x = bone->pos.x;
                bone->pos.x = self->start.x;
            } else {
                pos.x = 0.0f;
            }
            if (self->axes & 2) {
                pos.y = bone->pos.y;
                bone->pos.y = self->start.y;
            } else {
                pos.y = 0.0f;
            }
            if (self->axes & 4) {
                pos.z = bone->pos.z;
                bone->pos.z = self->start.z;
            } else {
                pos.z = 0.0f;
            }
            SubVec3(&self->translation, &pos, &self->last);
            AddVec3(&self->translation, &self->translation, &extra);
            CopyVec3(&self->last, &pos);
            far = (self->translation.x < -0.5f || self->translation.x > 0.5f)
               && (self->translation.y < -0.5f || self->translation.y > 0.5f);
            SetPos__20APEGDE_BoneComponentR4VEC3(bone, &bone->pos);
            self->modified = 1;
        }
    }
}
