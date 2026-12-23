/* Arena1CellblockCtrl_Init__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the mobys the cellblock control drives, works out the heights of its three
 * floors from the middle one and lines everything up.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0xC];
    void (*update)(struct Moby *self, float dt);    /* 0x1C */
    char pad_20[0x1C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct CellblockCtrlState {
    Moby *firstCell;                /* 0x00 */
    Moby *endCell;                  /* 0x04 */
    Moby *firstDoor;                /* 0x08 */
    Moby *endDoor;                  /* 0x0C */
    float speed;                    /* 0x10 */
    unsigned int field_14;          /* 0x14 */
    unsigned char floor;            /* 0x18 */
    unsigned char goingDown;        /* 0x19 */
    char pad_1A[2];
    float height;                   /* 0x1C */
    float stairOffset;              /* 0x20 */
    float top;                      /* 0x24 */
    float bottom;                   /* 0x28 */
    float field_2C;                 /* 0x2C */
    float floorHeights[3];          /* 0x30 */
    unsigned int sound;             /* 0x3C */
} CellblockCtrlState;

typedef struct Tie {
    char pad_00[0x34];
    float height;                   /* 0x34 */
} Tie;

typedef struct TieLink {
    Tie *tie;                       /* 0x00 */
} TieLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CellblockFloor {
    TieLink cells[6];               /* 0x00 */
    TieLink stairs[3];              /* 0x18 */
} CellblockFloor;

typedef struct CellblockCtrlParams {
    MobyLink screwlevators[6];      /* 0x00 */
    CellblockFloor floors[3];       /* 0x18 */
} CellblockCtrlParams;

typedef struct SoundInstance {
    unsigned int id;                /* 0x00 */
} SoundInstance;

extern SoundInstance G_invalidSoundHandle;
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void Arena1CellblockCtrl_SquareUp__FP4Moby(Moby *self);

int Arena1CellblockCtrl_Init__FP4Moby(Moby *self)
{
    CellblockCtrlState *state = self->state;
    CellblockCtrlParams *params = self->params;
    float height;

    {
        MobyType *type = MOBY_GetType__FUi(0xC99B2176);
        Moby *mobys = type->mobys;

        state->firstCell = mobys;
        state->endCell = mobys + type->numMobys;
    }
    {
        MobyType *type = MOBY_GetType__FUi(0xBEB249A7);
        Moby *mobys = type->mobys;

        state->firstDoor = mobys;
        state->endDoor = mobys + type->numMobys;
    }
    state->goingDown = 1;
    state->floor = 2;
    state->speed = 0.0f;
    state->field_14 = 0;
    state->field_2C = 0.0f;
    height = params->floors[1].cells[0].tie->height;
    state->height = height;
    state->stairOffset = params->floors[1].stairs[0].tie->height - height;
    state->floorHeights[0] = height + 19.988f;
    state->floorHeights[1] = height;
    state->floorHeights[2] = height - 19.988f;
    state->top = height + 19.988f + 0.012f;
    state->bottom = height - 19.988f - 19.988f - 0.012f;
    state->sound = G_invalidSoundHandle.id;
    Arena1CellblockCtrl_SquareUp__FP4Moby(self);
    return 1;
}
