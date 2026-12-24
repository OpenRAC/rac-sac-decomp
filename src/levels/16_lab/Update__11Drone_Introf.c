/* Update__11Drone_Introf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the drone along its entry curve and reports when it reaches the end.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Curve;

typedef struct DroneState {
    char pad_00[0xF4];
    unsigned char curvePoint;       /* 0xF4 */
} DroneState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    DroneState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct Drone_Intro;

typedef struct Drone_IntroVtbl {
    char pad_00[0x78];
    short hitEndOffset;             /* 0x78 */
    short pad_7A;
    void (*hitEnd)(void *self);     /* 0x7C */
} Drone_IntroVtbl;

typedef struct Drone_Intro {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    const Drone_IntroVtbl *vtbl;    /* 0x08 */
    const struct Curve *curve;      /* 0x0C */
} Drone_Intro;

extern float D_L16_002B8B00;
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const struct Curve *curve,
                                                      unsigned char *point, float speed, int a,
                                                      VEC3 *direction, float *distance, int b);
extern void MOBY_Moved__FP4Moby(Moby *moby);

void Update__11Drone_Introf(Drone_Intro *self, float deltaTime)
{
    Moby *moby = self->machine->moby;

    if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&moby->pos, self->curve,
                                                   &moby->state->curvePoint, D_L16_002B8B00, 1, 0,
                                                   0, 1))
        self->vtbl->hitEnd((char *)self + self->vtbl->hitEndOffset);
    MOBY_Moved__FP4Moby(moby);
}
