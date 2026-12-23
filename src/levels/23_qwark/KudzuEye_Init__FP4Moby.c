/* KudzuEye_Init__FP4Moby -- 1248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the kudzu eye up: resolves its placed links, enters it in the world grid,
 * prepares the two eye joints and the fight's counters, then starts the fight or
 * leaves that to the enemy wave.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby Moby;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                /* 0x00 */
        float y;                /* 0x04 */
        float z;                /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct AnimMixer {
    char pad_00[0xB4];
    void (*modifyJoints)(Moby *moby);   /* 0xB4 */
} AnimMixer;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;              /* 0x0C */
    int blocksPlayer;           /* 0x10 */
    int blocksCamera;           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct MobyLink {
    Moby *moby;                 /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    void *trigger;              /* 0x00 */
} TriggerLink;

typedef struct KudzuEyeParams {
    MobyLink links[3];          /* 0x00 */
    MobyLink wave;              /* 0x0C */
    TriggerLink triggers[3];    /* 0x10 */
} KudzuEyeParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[3];
    AnimMixer *mixer;           /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[4];
    KudzuEyeParams *params;     /* 0x54 */
    struct KudzuEyeState *state;    /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[4];
    unsigned int color;         /* 0x6C */
    char pad_70[4];
    unsigned short drawFlags;   /* 0x74 */
};

/* A moby's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;       /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char grid;         /* 0x03 */
    const Moby *owner;          /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;

typedef struct ANIM_Manipulator { char pad_00[0x34]; } ANIM_Manipulator;

typedef struct KudzuEyeState {
    WorldGridIntersectResult link;  /* 0x000 */
    MATRIX4 camera;             /* 0x008 */
    char pad_048[0x6C];
    ANIM_Manipulator yaw;       /* 0x0B4 */
    ANIM_Manipulator pitch;     /* 0x0E8 */
    char pad_11C[0x74];
    float unk_190;              /* 0x190 */
    int unk_194;                /* 0x194 */
    char pad_198[4];
    float healthScale;          /* 0x19C */
    float unk_1A0;              /* 0x1A0 */
    unsigned int flags;         /* 0x1A4 */
    unsigned char introDone;    /* 0x1A8 */
    unsigned char unk_1A9[3];   /* 0x1A9 */
} KudzuEyeState;

typedef struct GlobalVars {
    char pad_0000[0xF754];
    unsigned char unk_F754;     /* 0xF754 */
    unsigned char unk_F755;     /* 0xF755 */
} GlobalVars;

extern Moby *D_L23_0020C574;
extern const float D_L23_0020C578;
extern unsigned char D_L23_002AFE2D;
extern WorldGrid G_dynaGrid[];
extern const MATRIX4 g_identityMatrix;
extern int G_levelId;
extern GlobalVars *pGV;
extern const AVec3 _10AVec3Const$ONE;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, int attributes);
extern void KudzuEye_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int joint, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(AnimMixer *mixer, ANIM_Manipulator *manipulator);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void KudzuEye_Begin__FP4Moby(Moby *moby);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void Dirty__6ApeObj(ApeObj *object);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->index = 0xFFFF;
}

static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;        /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int KudzuEye_Init__FP4Moby(Moby *self)
{
    KudzuEyeParams *params = self->params;
    KudzuEyeState *state = self->state;
    unsigned int i;

    D_L23_0020C574 = self;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->links[0], 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->links[1], 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->links[2], 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[0])
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[1])
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[2]))
        return 0;

    InitLink(&state->link, self);
    AddLink(&state->link, GetCollisionAttributes(self));
    self->flags |= 0x400;
    self->drawFlags = 0xFFEC;
    self->mixer->modifyJoints = KudzuEye_ModifyJointsCallback__FP4Moby;
    CopyMatrix(&state->camera, &g_identityMatrix);
    MOBY_SnapMobyAnim__FP4MobyUif(self, 1, 0.0f);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->yaw, 3, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->yaw);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->pitch, 7, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->pitch);
    state->healthScale = 1.0f;
    ENEMYSTATS_GetHealth__FUiUib(0x611FBB6B, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    state->unk_1A0 = 0.0f;
    state->flags = 1;
    state->unk_190 = 0.0f;
    state->unk_194 = 0;
    for (i = 0; i < 3; i++)
        state->unk_1A9[i] = 0;

    if (pGV->unk_F755 != 0 && pGV->unk_F754 >= 4)
        KudzuEye_Begin__FP4Moby(self);
    else
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, KudzuEye_Begin__FP4Moby);
    self->flags &= ~0x20;
    if (!GLOBAL_GetFlagBit__FUiUc(0x1E, 0))
        D_L23_002AFE2D = 1;
    if (self->object != 0) {
        AVec3 scale;
        AVec3 value;

        SetVec(&value, D_L23_0020C578, D_L23_0020C578, D_L23_0020C578);
        scale.q = value.q;
        SetScale(self->object, &scale);
    }
    self->flags |= 0x2000000;
    self->flags &= ~0x10;
    self->color = 0xFF807373;
    return 1;
}
