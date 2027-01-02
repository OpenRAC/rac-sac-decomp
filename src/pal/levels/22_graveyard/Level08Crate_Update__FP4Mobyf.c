/* Level08Crate_Update__FP4Mobyf -- 1044 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts to fall when the object below the crate is triggered, keeps the crate in the
 * collision grid on the way down, and on landing deals damage and either comes to rest
 * or breaks apart.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                         /* 0x0F */
    const struct Moby *owner;                   /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];
} SOUND_ASSET_HANDLE;

typedef struct AudioEventConfig {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int field_10;
    unsigned char field_14;
} AudioEventConfig;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct CrateParams {
    float dropHeight;               /* 0x00 */
    struct Moby *trigger;           /* 0x04 */
    char pad_08[8];
    unsigned char staysIntact;      /* 0x10 */
} CrateParams;

typedef struct CrateState {
    WorldGridTransientLink link;    /* 0x00 */
    float fallSpeed;                /* 0x18 */
    float startHeight;              /* 0x1C */
} CrateState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CrateParams *params;            /* 0x54 */
    CrateState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern SOUND_ASSET_HANDLE D_L22_003C1F68;
extern SOUND_ASSET_HANDLE D_L22_003C1F70;
extern AudioEventConfig D_L22_002BB028;

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos,
    unsigned int e, int f);
extern void Level08Crate_DealDamage__FP4Moby(Moby *self);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float sizeX = max->x - min->x;
    float sizeZ = max->z - min->z;

    if (sizeX > 8.0f || sizeZ > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void UpdateGridLink(Moby *self, WorldGridTransientLink *link)
{
    MobyForm *form;
    VEC3 min __attribute__((aligned(16)));
    VEC3 max __attribute__((aligned(16)));
    unsigned int attributes;
    int bit;

    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->unk_0C != 0) {
        attributes |= 0x80;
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
    bit = (self->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

void Level08Crate_Update__FP4Mobyf(Moby *self, float dt)
{
    CrateParams *params = self->params;
    CrateState *state = self->state;

    if (self->mode == 0) {
        if (params->trigger->mode == 2) {
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        state->fallSpeed += 15.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (state->fallSpeed > 20.0f) {
            state->fallSpeed = 20.0f;
        }
        self->pos.y -= state->fallSpeed;
        UpdateGridLink(self, &state->link);

        if (self->pos.y < state->startHeight - params->dropHeight) {
            self->pos.y = state->startHeight - params->dropHeight;
            UpdateGridLink(self, &state->link);
            Level08Crate_DealDamage__FP4Moby(self);
            if (params->staysIntact) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F70, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                self->mode = 2;
            } else {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F68, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                AudioEvent_Create__FffffPC4VEC3Uib(D_L22_002BB028.field_00, D_L22_002BB028.field_04,
                    D_L22_002BB028.field_08, D_L22_002BB028.field_0C, &self->pos, D_L22_002BB028.field_10,
                    D_L22_002BB028.field_14);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    }
}
