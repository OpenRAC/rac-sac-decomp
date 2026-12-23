/* Update__9ArenaStunf -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blinks a stunned arena enemy between two looks every fourth update and
 * plays its stun animation back and forth between two times.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0x1C];
    int field_68;                   /* 0x68 */
} Moby;

typedef struct StunBlink {
    int counter;                    /* 0x00 */
    char pad_04[8];
    unsigned char lit;              /* 0x0C */
} StunBlink;

typedef struct StateMachine {
    void *first;                    /* 0x00 */
    void *current;                  /* 0x04 */
    void *previous;                 /* 0x08 */
    StunBlink *owner;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct StunParams {
    int field_00;                   /* 0x00 */
    float startTime;                /* 0x04 */
    float endTime;                  /* 0x08 */
} StunParams;

typedef struct ArenaStun {
    void *next;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    void *vtable;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
    StunParams *params;             /* 0x10 */
} ArenaStun;

extern int D_L03_002D9010[2];

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

void Update__9ArenaStunf(ArenaStun *self, float dt)
{
    StunBlink *blink = self->machine->owner;
    Moby *moby;
    float time;

    blink->counter--;
    moby = self->machine->moby;
    if ((blink->counter & 3) == 0) {
        blink->lit ^= 1;
        moby->field_68 = D_L03_002D9010[blink->lit];
    }
    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    if (time >= self->params->endTime) {
        moby->anim->speed = -1.0f;
    } else if (time <= self->params->startTime) {
        moby->anim->speed = 1.0f;
    }
}
