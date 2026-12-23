/* Arena1CellblockCtrl_GoToNewFloor__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the cellblock moving up or down at random and plays its two moving sounds.
 * Returns 0 if it is moving already.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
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

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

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

extern SoundHandle D_L03_003D5AD8[];
extern int rand(void);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c,
    float d);

int Arena1CellblockCtrl_GoToNewFloor__FP4Moby(Moby *self)
{
    CellblockCtrlState *state;

    if (self->mode != 0)
        return 0;
    state = self->state;
    state->field_14 = 0xFFFFFFFF;
    state->goingDown = rand() & 1;
    self->mode = 2;
    if (!SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L03_003D5AD8[0], 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L03_003D5AD8[1], 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    return 1;
}
