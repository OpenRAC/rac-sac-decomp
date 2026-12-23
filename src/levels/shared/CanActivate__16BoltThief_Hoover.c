/* CanActivate__16BoltThief_Hoover -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * A bolt thief already hoovering goes on until the state is done. Otherwise it
 * starts in mode 1, when nothing occupies it and there are bolts to take.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType MobyType;

typedef struct Navigate {
    char pad_00[0x48];
    float field_48;                 /* 0x48 */
    char pad_4C[0x14];
    float boltRadius;               /* 0x60 */
} Navigate;

typedef struct BoltThiefState {
    char pad_00[0x54];
    int field_54;                   /* 0x54 */
    char pad_58[0x7C];
    const void *activeState;        /* 0xD4 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *params;               /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct HooverData {
    char pad_00[0x34];
    unsigned char done;             /* 0x34 */
} HooverData;

typedef struct StateMachine {
    char pad_00[0xC];
    HooverData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HooverState {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HooverState;

extern int BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(const VEC3 *center, float radiusSquared);

int CanActivate__16BoltThief_Hoover(const HooverState *self)
{
    const Moby *moby = self->machine->moby;
    const Navigate *navigate = moby->params;
    const BoltThiefState *state = moby->state;
    int result;

    if (navigate->field_48 == 0.0f && state->activeState == self)
        return self->machine->data->done ^ 1;
    result = 0;
    if (moby->mode == 1 && state->field_54 == 0 &&
        (navigate->field_48 != 0.0f ||
         BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(&moby->pos,
                                               navigate->boltRadius * navigate->boltRadius)))
        result = 1;
    return result;
}
