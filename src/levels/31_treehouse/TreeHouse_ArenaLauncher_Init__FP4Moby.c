/* TreeHouse_ArenaLauncher_Init__FP4Moby -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the launcher's attention getter, marks five arena challenges as won
 * and registers the moby's bounds in the near or far dynamic grid.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
    float w;
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C; /* 0x0C */
    int unk_10; /* 0x10 */
    int unk_14; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

struct Moby;

typedef struct WorldGridIntersectResult {
    unsigned short index; /* 0x00 */
    unsigned char kind; /* 0x02 */
    unsigned char grid; /* 0x03 */
    struct Moby *owner; /* 0x04 */
} WorldGridIntersectResult;

typedef struct AttentionGetter {
    float values[6];
} AttentionGetter;

typedef struct ArenaLauncherState {
    WorldGridIntersectResult link; /* 0x00 */
    AttentionGetter attention; /* 0x08 */
} ArenaLauncherState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    ArenaLauncherState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void AttentionGetter_Reset__FP15AttentionGetterffff(AttentionGetter *getter, float a, float b, float c, float d);
extern void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int flag, unsigned short value, unsigned char bit);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ void SetChallengeWon(int challenge, unsigned int bit)
{
    int flag = (SectionOfChallenge(challenge) - 1) * 2;

    GLOBAL_SetFlagBitU16__FUiUsUc(flag, 1, bit);
    GLOBAL_SetFlagBitU16__FUiUsUc(flag + 126, 1, bit);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float x = max->x - min->x;
    float z = max->z - min->z;

    if (x > 8.0f || z > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

int TreeHouse_ArenaLauncher_Init__FP4Moby(Moby *self)
{
    ArenaLauncherState *state = self->state;
    WorldGridIntersectResult *link;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int kept;
    unsigned int attributes;

    AttentionGetter_Reset__FP15AttentionGetterffff(&state->attention, 1.0f, 1.0f, 1.0f, 1.0f);
    SetChallengeWon(1, 3);
    SetChallengeWon(7, 2);
    SetChallengeWon(13, 1);
    SetChallengeWon(19, 3);
    SetChallengeWon(25, 0);
    link = &state->link;
    link->kind = 2;
    link->index = 0xFFFF;
    link->owner = self;
    form = &self->type->forms[self->form];
    kept = self->flags & 0x1420;
    attributes = kept | 1;
    if (form->unk_0C != 0) {
        attributes = kept | 0x81;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
    return 1;
}
