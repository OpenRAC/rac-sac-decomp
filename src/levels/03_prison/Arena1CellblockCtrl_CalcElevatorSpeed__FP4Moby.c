/* Arena1CellblockCtrl_CalcElevatorSpeed__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the elevator speed: it slows down with the distance left on the way
 * to the last floor, and picks up speed to a limit before that.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CellblockState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
    int floorsLeft;                 /* 0x14 */
    unsigned char floor;            /* 0x18, from 1 to 3 */
    unsigned char goingDown;        /* 0x19 */
    float height;                   /* 0x1C */
    char pad_20[0xC];
    float travel;                   /* 0x2C */
    float floorHeights[3];          /* 0x30 */
    int sound;                      /* 0x3C */
} CellblockState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    CellblockState *state;          /* 0x58 */
} Moby;

/* The height of one floor. */
#define FLOOR_HEIGHT 19.988f

/* Eases from a to b while t goes from zero to one. */
static __inline__ float Ease(const float *a, const float *b, float t)
{
    float value;

    if (t <= 0.0001f) {
        value = *a;
    } else if (t >= 0.999f) {
        value = *b;
    } else {
        float square = t * t;

        value = (*b - *a) * (square * -2.0f * t + square * 3.0f) + *a;
    }
    return value;
}

void Arena1CellblockCtrl_CalcElevatorSpeed__FP4Moby(Moby *self)
{
    CellblockState *state = self->state;

    if (state->floorsLeft == 0) {
        float from = 0.0f;
        float to = 2.0f;

        state->speed = Ease(&from, &to, state->travel / (3.0f * FLOOR_HEIGHT));
        if (state->speed < 0.3f) {
            state->speed = 0.3f;
        }
    } else {
        state->speed += 0.025f;
        if (state->speed > 2.0f) {
            state->speed = 2.0f;
        }
    }
}
