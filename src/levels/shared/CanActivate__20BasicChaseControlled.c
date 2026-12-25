/* CanActivate__20BasicChaseControlled -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the chase when a chase action is set and its value is 0, and the target
 * point lies between the nearest and the farthest distance; a running chase has
 * its own nearest one.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BasicChaseControlledConfig {
    unsigned int anim;   /* 0x00 */
    float speed;         /* 0x04 */
    float minDistActive; /* 0x08 */
    float minDist;       /* 0x0C */
    float maxDist;       /* 0x10 */
} BasicChaseControlledConfig;

typedef struct BasicChaseControlled {
    char pad_00[0x04];
    StateMachine *machine;                    /* 0x04 */
    char pad_08[0x04];
    const VEC2 *target;                       /* 0x0C */
    const BasicChaseControlledConfig *config; /* 0x10 */
    const int *action;                        /* 0x14 */
} BasicChaseControlled;

int CanActivate__20BasicChaseControlled(BasicChaseControlled *self)
{
    Moby *moby = self->machine->moby;
    float dx;
    float dz;
    float distSq;

    if (self->action == 0 || *self->action != 0) {
        return 0;
    }
    dx = self->target->x - moby->pos.x;
    dz = self->target->z - moby->pos.z;
    distSq = dx * dx + dz * dz;
    if (self->machine->active == (State *)self) {
        return distSq >= self->config->minDistActive * self->config->minDistActive
            && distSq <= self->config->maxDist * self->config->maxDist;
    }
    return distSq >= self->config->minDist * self->config->minDist
        && distSq <= self->config->maxDist * self->config->maxDist;
}
