/* AmoeboidSmall_Update__FP4Mobyf -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a small amoeboid: on the first frame registers it with the controller and the
 * dynamic grid, then runs its alert detection and either explodes it or steps its
 * state machine.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Amoeboid_Spawn__FP4Moby.c.
 */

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
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[8];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct State {
    char pad_00[0x50];
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
    char pad_08[0x7C];
} StateMachine;

typedef struct AmoeboidSmallParams {
    char pad_00[0x3C];
    Moby *alertMoby;                        /* 0x3C */
    char pad_40[0x10];
    unsigned char explodes;                 /* 0x50 */
} AmoeboidSmallParams;

typedef struct AmoeboidSmallState {
    char pad_00[8];
    WorldGridTransientLink link;            /* 0x008 */
    char pad_20[0x20];
    char alert[0x17];                       /* 0x040 */
    unsigned char inGrid;                   /* 0x057 */
    unsigned char suspended;                /* 0x058 */
    char pad_59[0xB];
    unsigned char unk_64;                   /* 0x064 */
    char pad_65[0x37];
    StateMachine machine;                   /* 0x09C */
    State unk_120;                          /* 0x120 */
    char pad_170[0xB8];
    Moby *unk_228;                          /* 0x228 */
} AmoeboidSmallState;

struct Moby {
    VEC4 matrix[4];                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    AmoeboidSmallParams *params;            /* 0x54 */
    AmoeboidSmallState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern char D_L16_00275C68[];
extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void AmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *target,
    const void *config, void *data, const VEC4 *matrix, unsigned int level);
extern void Update__12StateMachinef(StateMachine *self, float dt);

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
}

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes, int index)
{
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[index], link, min, max,
        attributes);
}

/* Boxes wider than 8 units go to the second grid. */
static __inline__ int GetGridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void Spawn(Moby *self, WorldGridTransientLink *link)
{
    VEC4 min;
    VEC4 max;
    unsigned int attributes;

    InitLink(link, self);
    attributes = GetGridAttributes(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner)) {
        AddToGrid(link, (VEC3 *)&min, (VEC3 *)&max, attributes, GetGridIndex((VEC3 *)&min, (VEC3 *)&max));
    }
}

void AmoeboidSmall_Update__FP4Mobyf(Moby *self, float dt)
{
    AmoeboidSmallParams *params = self->params;
    AmoeboidSmallState *state = self->state;

    if (self->phase == 0) {
        if (state->suspended == 0) {
            AmoeboidSmall_AddController__FP4Moby(self);
            Spawn(self, &state->link);
            state->inGrid = 1;
        }
        self->phase = 1;
    }
    if (state->unk_228 != 0 && (state->unk_228->flags & 6)) {
        state->unk_228 = 0;
    }
    if (!IsInState(&state->machine, &state->unk_120)) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->alertMoby, self,
            D_L16_00275C68, state->alert, self->matrix, 2);
    }
    if (state->unk_64 != 0 && params->explodes != 0) {
        AmoeboidSmall_Explode__FP4Moby(self);
    } else {
        Update__12StateMachinef(&state->machine, dt);
    }
}
