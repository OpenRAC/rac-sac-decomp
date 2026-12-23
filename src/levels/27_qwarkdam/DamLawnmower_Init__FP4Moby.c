/* DamLawnmower_Init__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the lawnmower up at rest and silent, and arms its skill point on the first visit.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    char pad_40[8];
    struct MobyInstance *instance;  /* 0x48 */
    char pad_4C[0xC];
    struct DamLawnmowerState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct MobyInstance {
    char pad_00[0xB4];
    void (*modifyJoints)(Moby *);   /* 0xB4 */
} MobyInstance;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct DamLawnmowerState {
    VEC3 heading;                   /* 0x00 */
    VEC3 wantedHeading;             /* 0x0C */
    VEC3 velocity;                  /* 0x18 */
    float unk_24;                   /* 0x24 */
    float unk_28;                   /* 0x28 */
    float unk_2C;                   /* 0x2C */
    float unk_30;                   /* 0x30 */
    unsigned int meshId;            /* 0x34 */
    float unk_38;                   /* 0x38 */
    int unk_3C;                     /* 0x3C */
    SoundHandle sounds[3];          /* 0x40 */
} DamLawnmowerState;

/* What the skill points of this level remember between visits. */
typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char unk_08;           /* 0x08 */
    char pad_09[3];
    unsigned char unk_0C;           /* 0x0C */
} SkillPointTempData;

extern VEC3 g_zeroVec3;
extern SoundHandle G_invalidSoundHandle;
extern unsigned char g_moby_firstInit;
extern SkillPointTempData g_skillPointTempData;
extern Moby *D_L27_0020B744;

extern unsigned int NAVMESH_GetMeshIdFromPoint__FPC4VEC4P4VEC3PUi(const VEC3 *point, VEC3 *normal, unsigned int *flags);
extern void DamLawnmower_ModifyJoints__FP4Moby(Moby *moby);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int DamLawnmower_Init__FP4Moby(Moby *self)
{
    DamLawnmowerState *state = self->state;

    CopyVector(&state->heading, &self->up);
    CopyVector(&state->wantedHeading, &self->up);
    CopyVector(&state->velocity, &g_zeroVec3);
    state->unk_24 = state->unk_28 = state->unk_2C = 0.0f;
    state->unk_30 = 0.0f;
    state->meshId = NAVMESH_GetMeshIdFromPoint__FPC4VEC4P4VEC3PUi(&self->pos, 0, 0);
    state->unk_38 = 0.0f;
    state->unk_3C = 0;
    state->sounds[0] = G_invalidSoundHandle;
    state->sounds[1] = G_invalidSoundHandle;
    state->sounds[2] = G_invalidSoundHandle;
    self->timer = 0.0f;
    self->flags |= 0x30;
    self->instance->modifyJoints = DamLawnmower_ModifyJoints__FP4Moby;
    D_L27_0020B744 = self;
    if (g_moby_firstInit && !GLOBAL_GetFlagBit__FUiUc(0x1F, 1)) {
        g_skillPointTempData.unk_0C = 1;
        g_skillPointTempData.unk_08 = 0;
    }
    self->flags |= 0x2000000;
    return 1;
}
