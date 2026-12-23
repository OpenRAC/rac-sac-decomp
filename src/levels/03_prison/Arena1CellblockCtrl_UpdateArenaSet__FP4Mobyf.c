/* Arena1CellblockCtrl_UpdateArenaSet__FP4Mobyf -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lines the arena set up, turns the six screwlevators while the cellblock moves and
 * updates the cells and doors it drives.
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

typedef struct CellblockCtrlParams {
    Moby *screwlevators[6];         /* 0x00 */
} CellblockCtrlParams;

extern void Arena1CellblockCtrl_SquareUp__FP4Moby(Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern float SOUND_GetPitchScale__FUi(unsigned int handle);
extern void Arena1Screwlevator_Move__FP4Mobyff(Moby *self, float speed, float pitch);

void Arena1CellblockCtrl_UpdateArenaSet__FP4Mobyf(Moby *self, float dt)
{
    CellblockCtrlState *state = self->state;
    CellblockCtrlParams *params = self->params;
    float pitch;
    Moby *moby;

    Arena1CellblockCtrl_SquareUp__FP4Moby(self);
    if (SOUND_IsHandleValid__FUi(state->sound))
        pitch = SOUND_GetPitchScale__FUi(state->sound);
    else
        pitch = 0.5f;
    if (self->mode == 1 || self->mode == 2) {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            float speed = state->speed;

            if (state->goingDown)
                speed = -speed;
            Arena1Screwlevator_Move__FP4Mobyff(params->screwlevators[i], speed, pitch);
        }
    }
    for (moby = state->firstCell; moby != state->endCell; moby++)
        moby->type->update(moby, dt);
    for (moby = state->firstDoor; moby != state->endDoor; moby++)
        moby->type->update(moby, dt);
}
