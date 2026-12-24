/* PostAnimCallback__18JackState_ThrowHatP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the hat from the hand, once, when the throw animation has reached a third of a
 * second. It flies to the current point of the path.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ApeObj {
    char pad_00[0x10];
    float animSpeed;            /* 0x10 */
} ApeObj;

typedef struct State {
    int field_00;
    void *owner;                /* 0x04 */
    const void *vtbl;           /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    void *transient;            /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct JackData {
    char pad_00[0x20];
    unsigned int anim;          /* 0x20 */
    StateMachine machine;       /* 0x24 */
    char pad_38[0x19];
    unsigned char pathIndex;    /* 0x51 */
    char pad_52[0x52];
    State walkPath;             /* 0xA4 */
} JackData;

typedef struct Moby {
    char pad_00[0x48];
    ApeObj *object;             /* 0x48 */
    char pad_4C[8];
    struct JackParams *params;  /* 0x54 */
    JackData *state;            /* 0x58 */
} Moby;

typedef struct ThrowHatData {
    unsigned char thrown;       /* 0x00 */
    int unk_04;                 /* 0x04 */
} ThrowHatData;

typedef struct JackState_ThrowHat {
    int field_00;
    StateMachine *machine;      /* 0x04 */
} JackState_ThrowHat;

typedef struct JackParams {
    char pad_00[0x10];
    Moby *pathNodes[4];         /* 0x10 */
} JackParams;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern Moby *JackChaseHat_Launch__FP4MobyPC4VEC3T0(Moby *moby, const VEC3 *pos, Moby *target);

void PostAnimCallback__18JackState_ThrowHatP4Moby(JackState_ThrowHat *self, Moby *moby)
{
    JackParams *params = moby->params;
    JackData *state = moby->state;
    ThrowHatData *data = self->machine->transient;

    if (!data->thrown && state->anim == 0x17) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.33333334f) {
            VEC3 pos;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 0x29, 1, 0);
            JackChaseHat_Launch__FP4MobyPC4VEC3T0(moby, &pos, params->pathNodes[state->pathIndex]);
            data->thrown = 1;
        }
    }
}
