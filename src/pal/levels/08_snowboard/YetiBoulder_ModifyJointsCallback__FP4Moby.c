/* YetiBoulder_ModifyJointsCallback__FP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the boulder go when the throw animation is done: moves it to its bone, gives it
 * its first velocity and shows it. From then on its bone stays at the origin.
 * The upward velocity is stored once scaled and again with the lift added, as the retail code does.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct YetiBoulderState {
    VEC3 velocity;                  /* 0x00 */
    VEC3 target;                    /* 0x0C */
    VEC3 lastPos;                   /* 0x18 */
} YetiBoulderState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    YetiBoulderState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                       /* 0x14 */
} APEGDE_BoneComponent;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *pos);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void YetiBoulder_ModifyJointsCallback__FP4Moby(Moby *self)
{
    if (self->mode == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        MATRIX4 bone;
        VEC3 *velocity;

        MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(self, &bone, 1);
        Copy3(&self->matrix.pos, &bone.pos);
        self->mode = 2;
        self->timer = 12.0f;
        velocity = &self->state->velocity;
        Scale(velocity, &self->matrix.forward, 2.0f * (1.0f / 25.0f));
        velocity->y += 8.0f * (1.0f / 25.0f);
        if (self->object != 0)
            SetVisible__6ApeObjbT1(self->object, 1, 0);
    }
    if (self->mode >= 2) {
        APEGDE_BoneComponent *component = ANIM_GetBoneComponents__FPC4MobyUi(self, 1);

        if (component != 0) {
            Set(&component->pos, 0.0f, 0.0f, 0.0f);
            SetPos__20APEGDE_BoneComponentR4VEC3(component, &component->pos);
        }
    }
}
