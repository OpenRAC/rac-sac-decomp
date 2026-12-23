/* ExpatPedestrian_Init__FP4Moby -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets an expat pedestrian up: enters it in the dynamic world grid, installs its
 * animation callbacks and puts its state, its head manipulator and its first
 * animation in place. It is not spawned during the first vehicle challenge.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaWeight_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);       /* 0xB0 */
    void (*modifyJoints)(Moby *moby);   /* 0xB4 */
} MobyAnim;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

/* A moving object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;                     /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct PedestrianState {
    char pad_00[8];
    WorldGridIntersectResult link;  /* 0x08 */
    VEC3 velocity;                  /* 0x10 */
    int unk_1C;                     /* 0x1C */
    int unk_20;                     /* 0x20 */
    ANIM_Manipulator manipulator;   /* 0x24 */
    QUAT rotation;                  /* 0x58 */
    int unk_68;                     /* 0x68 */
    int unk_6C;                     /* 0x6C */
    int unk_70;                     /* 0x70 */
    unsigned char unk_74;           /* 0x74 */
    unsigned char unk_75;           /* 0x75 */
    char pad_76[2];
    VEC3 lastPos;                   /* 0x78 */
    VEC3 offset;                    /* 0x84 */
    unsigned char unk_90;           /* 0x90 */
    char pad_91[3];
    float groundHeight;             /* 0x94 */
    int unk_98;                     /* 0x98 */
} PedestrianState;

extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern const QUAT D_L17_0032CDA0;

extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
                                                           unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(MobyAnim *mixer,
                                                                   ANIM_Manipulator *manipulator);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void ExpatPedestrian_ModifyJointsCallback__FP4Moby(Moby *self);
extern void ExpatPedestrian_PostAnimCallback__FP4Moby(Moby *self);
extern void ExpatPedestrian_ChangeSubstate__FP4MobyUi(Moby *self, unsigned int substate);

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
    link->cell = 0xFFFF;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetSeeThrough(Moby *moby, int on)
{
    moby->flags = (moby->flags & ~0x400) | (on << 10);
}

int ExpatPedestrian_Init__FP4Moby(Moby *self)
{
    PedestrianState *state;

    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 1)
        return -1;
    state = self->state;
    SetSeeThrough(self, G_levelId == 17);
    InitLink(&state->link, self);
    AddLink(&state->link, GetCollisionAttributes(self) | 8);
    state->rotation = D_L17_0032CDA0;
    state->unk_68 = 0;
    state->unk_6C = 0;
    self->anim->modifyJoints = ExpatPedestrian_ModifyJointsCallback__FP4Moby;
    self->anim->postAnim = ExpatPedestrian_PostAnimCallback__FP4Moby;
    state->unk_70 = 0;
    state->unk_74 = 0;
    Clear(&state->velocity);
    state->unk_1C = 0;
    state->unk_20 = 0;
    ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 0);
    state->rotation = D_L17_0032CDA0;
    state->unk_75 = 0;
    state->unk_90 = 0;
    state->groundHeight = self->pos.z;
    Copy(&state->lastPos, &self->pos);
    Clear(&state->offset);
    state->unk_98 = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->manipulator, 13, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->anim, &state->manipulator);
    MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
    return 1;
}
