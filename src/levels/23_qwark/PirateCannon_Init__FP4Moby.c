/* PirateCannon_Init__FP4Moby -- 724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a pirate cannon: resolves its links, enters it in the dynamic world
 * grid, attaches its two joint manipulators and picks its first firing delay.
 * Adapted from rac-sac-decomp src/levels/shared/Lvl07Generator_Init__FP4Moby.c.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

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

struct Moby;

typedef struct ANIM_Mixer {
    char pad_00[0xB4];
    void (*modifyJoints)(struct Moby *moby);    /* 0xB4 */
} ANIM_Mixer;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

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
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct TriggerLink {
    void *trigger;                  /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct PirateCannonParams {
    TriggerLink trigger;            /* 0x00 */
    MobyLink gunner;                /* 0x04 */
    MobyLink unk_08;                /* 0x08 */
    MobyLink unk_0C;                /* 0x0C */
} PirateCannonParams;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct PirateCannonState {
    WorldGridIntersectResult link;  /* 0x00 */
    ANIM_Manipulator yaw;           /* 0x08 */
    ANIM_Manipulator pitch;         /* 0x3C */
    unsigned int target;            /* 0x70 */
    int unk_74;                     /* 0x74 */
    int unk_78;                     /* 0x78 */
    int unk_7C;                     /* 0x7C */
    int unk_80;                     /* 0x80 */
    float aimX;                     /* 0x84 */
    float aimZ;                     /* 0x88 */
    VEC3 aim;                       /* 0x8C */
    float health;                   /* 0x98 */
    int sound;                      /* 0x9C */
    unsigned char unk_A0;           /* 0xA0 */
} PirateCannonState;

typedef struct FloatRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} FloatRange;

extern VEC3 g_zeroVec3;
extern int G_invalidSoundHandle;
extern int G_levelId;
extern FloatRange D_L23_00244318;

extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int optional);
extern void PirateCannon_GetGunnerMat__FP4MobyP7MATRIX4(Moby *self, MATRIX4 *matrix);
extern void PirateCannon_ModifyJoints__FP4Moby(Moby *self);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator,
                                                           unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer,
                                                                    ANIM_Manipulator *manipulator);
extern Moby *ENEMYTARGET_GetNextTarget__FPUi(unsigned int *target);
extern int rand(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);

static __inline__ void CopyVec(VEC3 *a, const VEC3 *b)
{
    a->x = b->x;
    a->y = b->y;
    a->z = b->z;
}

static __inline__ float RandomFloat(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077392578125e-10f);
}

int PirateCannon_Init__FP4Moby(Moby *self)
{
    PirateCannonParams *params = self->params;
    PirateCannonState *state = self->state;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_0C, 0);
    if ((params->unk_08.moby != 0 && params->unk_0C.moby == 0)
        || (params->unk_08.moby == 0 && params->unk_0C.moby != 0))
        return 0;
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->gunner, 0))
        PirateCannon_GetGunnerMat__FP4MobyP7MATRIX4(self, &params->gunner.moby->matrix);
    self->mixer->modifyJoints = PirateCannon_ModifyJoints__FP4Moby;

    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x10);

    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->yaw, 2, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->yaw);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->pitch, 3, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->pitch);

    if (!ENEMYTARGET_GetNextTarget__FPUi(&state->target))
        return 0;
    state->unk_74 = 0;
    state->unk_78 = 0;
    state->unk_7C = 0;
    state->unk_80 = 0;
    state->aimX = g_zeroVec3.x;
    state->aimZ = g_zeroVec3.z;
    CopyVec(&state->aim, &g_zeroVec3);
    state->unk_A0 = 0;
    state->sound = G_invalidSoundHandle;
    self->timer = RandomFloat(D_L23_00244318.min, D_L23_00244318.max);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0x52E9E478, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    return 1;
}
