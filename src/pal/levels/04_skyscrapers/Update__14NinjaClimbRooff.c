/* Update__14NinjaClimbRooff -- 256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Raises the ninja by the step of the climb table that fits the animation time, and
 * moves him forward onto the roof during the middle part of the animation.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    int flags;                              /* 0x64 */
} Moby;

typedef struct ClimbRoofData {
    unsigned char step;                     /* 0x00 */
} ClimbRoofData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    ClimbRoofData *data;                    /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaClimbRoof {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    VEC3 startPos;                          /* 0x0C */
} NinjaClimbRoof;

/* One part of the climb: its end in the animation and the rise per frame. */
typedef struct ClimbStep {
    float endTime;                          /* 0x00 */
    float rise;                             /* 0x04 */
} ClimbStep;

extern const ClimbStep D_L04_002CE298[];
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

/* Moves a position along the ground by a distance in the given direction. */
static __inline__ void MoveAlong(VEC3 *pos, const VEC3 *direction, float distance)
{
    float x = direction->x * distance;
    float z = direction->z * distance;

    pos->x += x;
    pos->z += z;
}

void Update__14NinjaClimbRooff(NinjaClimbRoof *self, float dt)
{
    Moby *moby = self->machine->moby;
    ClimbRoofData *data = self->machine->data;

    if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (time > D_L04_002CE298[data->step].endTime) {
            data->step++;
        }
        moby->pos.y += D_L04_002CE298[data->step].rise;
        if (time >= 4.0f / 30.0f && time <= 29.0f / 30.0f) {
            MoveAlong(&moby->pos, &moby->forward, 1.25f * (1.0f / 25.0f));
        }
    }
}
