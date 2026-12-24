/* Lvl07Elevator_Init__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the elevator, puts it at the end of its path if the last continue point
 * lies beyond it, aligns the attached ties and enters it in the dynamic grid.
 * As in the retail code, the height of each tie is stored with the copied
 * position and then overwritten with the offset height.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08Elevator_Init__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    u8 category;                            /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    u8 kind;                                /* 0x0E */
    u8 grid;                                /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Curve {
    int field_00;                           /* 0x00 */
    VEC4 *points;                           /* 0x04 */
    char pad_08[0xC];
    u8 numPoints;                           /* 0x14 */
} Curve;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Tie;

typedef struct ElevatorParams {
    char pad_00[0x10];
    Curve *path;                            /* 0x10 */
    char pad_14[0xC];
    Tie *ties[4];                           /* 0x20 */
    int field_30;                           /* 0x30 */
    u32 continuePoint;                      /* 0x34 */
} ElevatorParams;

typedef struct ElevatorState {
    WorldGridTransientLink link;            /* 0x00 */
    int field_18;                           /* 0x18 */
    float tieOffset;                        /* 0x1C */
    u8 pathPoint;                           /* 0x20 */
    u8 field_21;                            /* 0x21 */
    u8 field_22;                            /* 0x22 */
    u8 field_23;                            /* 0x23 */
    int moveSound;                          /* 0x24 */
    int field_28;                           /* 0x28 */
} ElevatorState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    u8 form;                                /* 0x44 */
    u8 mode;                                /* 0x45 */
    char pad_46[0xE];
    ElevatorParams *params;                 /* 0x54 */
    ElevatorState *state;                   /* 0x58 */
    char pad_5C[8];
    u32 flags;                              /* 0x64 */
};

typedef struct ContinueParams {
    char pad_00[8];
    u8 index;                               /* 0x08 */
} ContinueParams;

typedef struct ContinueMoby {
    char pad_00[0x54];
    ContinueParams *params;                 /* 0x54 */
} ContinueMoby;

typedef struct SoundRef {
    int handle;
} SoundRef;

extern SoundRef G_invalidSoundHandle;
extern u8 g_moby_firstInit;
extern WorldGrid G_dynaGrid[];
extern ContinueMoby *ContinuePoint_GetLastCP__Fv(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, u32 attributes);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, u32 attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

/* Enters a moby in the dynamic grid with the attributes of its form. */
static __inline__ void RegisterInGrid(Moby *self, WorldGridTransientLink *link)
{
    VEC3 min;
    VEC3 max;
    MobyForm *form = &self->type->forms[self->form];
    u32 attributes = (self->flags & 0x1420) | 1;
    int bit;

    if (form->field_0C != 0) {
        attributes |= 0x80;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    bit = (self->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

int Lvl07Elevator_Init__FP4Moby(Moby *self)
{
    ElevatorState *state = self->state;
    ElevatorParams *params = self->params;
    ContinueMoby *last;
    u32 i;

    state->field_18 = 0;
    state->field_23 = 0;
    state->field_21 = 0;
    state->moveSound = G_invalidSoundHandle.handle;
    state->field_28 = G_invalidSoundHandle.handle;
    last = ContinuePoint_GetLastCP__Fv();
    if (last != 0 && last->params->index >= params->continuePoint) {
        state->field_22 = 0;
        state->pathPoint = params->path->numPoints - 1;
        CopyVec(&self->pos, (VEC3 *)&params->path->points[state->pathPoint]);
        self->mode = 2;
    } else {
        self->mode = 0;
    }
    state->tieOffset = -0.507f;
    for (i = 0; i < 4; i++) {
        CopyVec(&params->ties[i]->pos, &self->pos);
        params->ties[i]->pos.y = self->pos.y + state->tieOffset;
    }
    if (g_moby_firstInit) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x16A);
    }
    state->link.kind = 2;
    state->link.owner = self;
    state->link.previous = 0;
    state->link.next = 0;
    RegisterInGrid(self, &state->link);
    return 1;
}
