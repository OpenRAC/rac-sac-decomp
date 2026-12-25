/* HenchbotHS_IsChasing__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the entry of the henchbot in its enemy controller is marked as chasing.
 */

typedef struct Moby Moby;

typedef struct EnemyEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemyEntry;

typedef struct EnemyControllerState {
    EnemyEntry entries[12];         /* 0x00 */
} EnemyControllerState;

typedef struct HenchbotState {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    int controllerIndex;            /* 0x24 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
};

int HenchbotHS_IsChasing__FP4Moby(Moby *self)
{
    HenchbotState *state = self->state;
    EnemyControllerState *controller = state->controller->state;

    return controller->entries[state->controllerIndex].flags & 1;
}
