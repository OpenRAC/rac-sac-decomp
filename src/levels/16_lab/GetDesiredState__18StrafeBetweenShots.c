/* GetDesiredState__18StrafeBetweenShots -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the strafe when the controller no longer wants it, moves back into
 * view first when needed, and otherwise keeps the sub-state the controller
 * asks for, drawing a new number of shots when it is this one.
 */

struct State;
struct StateMachine;
struct StrafeController;

typedef struct StrafeControllerVtbl {
    char pad_00[0x10];
    short offset;               /* 0x10 */
    int (*check)(void *self);   /* 0x14 */
} StrafeControllerVtbl;

typedef struct StrafeConfig {
    char pad_00[0x60];
    int minShots;               /* 0x60 */
    int maxShots;               /* 0x64 */
} StrafeConfig;

typedef struct StrafeController {
    char pad_00[8];
    const StrafeControllerVtbl *vtbl; /* 0x08 */
    struct State *frustumState; /* 0x0C */
    char pad_10[0x30 - 0x10];
    int shotsLeft;              /* 0x30 */
    char pad_34[0x3C - 0x34];
    StrafeConfig *config;       /* 0x3C */
} StrafeController;

typedef struct StrafeBetweenShots {
    char pad_00[4];
    struct StateMachine *machine; /* 0x04 */
    char pad_08[0x0C - 0x08];
    StrafeController *controller; /* 0x0C */
} StrafeBetweenShots;

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);
extern struct State *GetDesiredSubState__16StrafeController(StrafeController *self);
extern int MoveIntoFrustum__16StrafeController(StrafeController *self);
extern int rand(void);

static __inline__ int CheckActive(StrafeController *controller)
{
    return controller->vtbl->check((char *)controller + controller->vtbl->offset);
}

static __inline__ int Random(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ int RandomRange(int min, int max)
{
    return min + Random(max - min);
}

struct State *GetDesiredState__18StrafeBetweenShots(StrafeBetweenShots *self)
{
    struct State *state;

    if (!CheckActive(self->controller)) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    if (MoveIntoFrustum__16StrafeController(self->controller)) {
        return self->controller->frustumState;
    }
    if (self->controller->shotsLeft == 0) {
        state = GetDesiredSubState__16StrafeController(self->controller);
        if (state == (struct State *)self) {
            self->controller->shotsLeft = RandomRange(self->controller->config->minShots,
                                                      self->controller->config->maxShots);
        }
        return state;
    }
    return (struct State *)self;
}
