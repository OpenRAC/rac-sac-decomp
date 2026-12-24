/* JackChaseHat_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a thrown hat: destroys its trail, stops its flying sound and shows and sounds
 * the puff in its place.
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

struct Moby;

/* The first member is the ribbon group that trails behind the hat. */
typedef struct RIBBON_LinearGroup {
    int data[7];
} RIBBON_LinearGroup;

typedef struct HatState {
    RIBBON_LinearGroup trail;       /* 0x00 */
    struct Moby *target;            /* 0x1C */
    struct Moby *owner;             /* 0x20 */
    VEC3 dir;                       /* 0x24 */
    float field_30;                 /* 0x30 */
    float distance;                 /* 0x34 */
    float speed;                    /* 0x38 */
    int sound;                      /* 0x3C */
} HatState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;      /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HatState *state;            /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L10_003B1CC0;
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);

void JackChaseHat_Term__FP4Moby(Moby *self)
{
    HatState *state = self->state;
    VEC3 *pos = (VEC3 *)&self->pos;

    PAR_DestroyGroup__FP9PAR_Group(&state->trail);
    MOBY_StopSound__FUi(state->sound);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, pos);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L10_003B1CC0, pos, 1.0f, 1.0f,
                                                                    1, 1.0f, 1.0f, 1.0f);
}
