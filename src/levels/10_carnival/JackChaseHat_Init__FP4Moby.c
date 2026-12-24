/* JackChaseHat_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a thrown hat up: starts its animation and its ribbon trail and clears the rest
 * of its state.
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

extern int D_L10_0026E0BC;
extern const int D_L10_002AE9F0[];
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    RIBBON_LinearGroup *group, int capacity, const void *settings);

int JackChaseHat_Init__FP4Moby(Moby *self)
{
    HatState *state = self->state;

    MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
        &state->trail, D_L10_0026E0BC, D_L10_002AE9F0);
    state->field_30 = 0.0f;
    state->speed = 0.0f;
    state->target = 0;
    state->owner = 0;
    state->distance = 0.0f;
    return 1;
}
