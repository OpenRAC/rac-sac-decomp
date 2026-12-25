/* CanActivate__10BasicChase -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the chase when it is not cooling down and the target lies between the
 * nearest and the farthest distance; a running chase has its own nearest one.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct ChaseData {
    int timer; /* 0x00 */
} ChaseData;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;         /* 0x04 */
    char pad_08[0x04];
    ChaseData *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BasicChaseConfig {
    unsigned int anim;            /* 0x00 */
    float minDistActive;          /* 0x04 */
    float minDist;                /* 0x08 */
    float maxDist;                /* 0x0C */
    const NavigateParams *params; /* 0x10 */
    int duration;                 /* 0x14 */
    int cooldown;                 /* 0x18 */
} BasicChaseConfig;

typedef struct BasicChase {
    char pad_00[0x04];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x04];
    Navigate *navigate;             /* 0x0C */
    const BasicChaseConfig *config; /* 0x10 */
    int cooldown;                   /* 0x14 */
    State *nextState;               /* 0x18 */
    Moby *controller;               /* 0x1C */
    const unsigned char *index;     /* 0x20 */
} BasicChase;

extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int index, const VEC3 *pos);

int CanActivate__10BasicChase(BasicChase *self)
{
    float distSq;

    if (self->cooldown > 0) {
        return 0;
    }
    distSq = ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(0, &self->machine->moby->pos);
    if (self->machine->active == (State *)self) {
        return distSq >= self->config->minDistActive * self->config->minDistActive
            && distSq <= self->config->maxDist * self->config->maxDist;
    }
    return distSq >= self->config->minDist * self->config->minDist
        && distSq <= self->config->maxDist * self->config->maxDist;
}
