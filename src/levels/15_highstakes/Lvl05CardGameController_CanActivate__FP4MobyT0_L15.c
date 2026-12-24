/* Lvl05CardGameController_CanActivate__FP4MobyT0 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a moby may be activated. When the current game's first link is set, or its
 * second one once part 2 can start, only the linked moby may: its status becomes 2 and the
 * link is cleared. Otherwise the previous moby must exist with the lowest flag bit clear.
 */

typedef struct ControllerParams {
    char pad_00[0x4];
    int status; /* 0x04 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    void *params; /* 0x54 */
    void *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct GameParams {
    Moby *first; /* 0x00 */
    Moby *second; /* 0x04 */
} GameParams;

typedef struct GameState {
    char pad_00[0x64];
    unsigned char canStartPart2; /* 0x64 */
} GameState;

extern Moby *D_L15_0025A1F4;

int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *self, Moby *previous)
{
    GameParams *params = D_L15_0025A1F4->params;
    GameState *state = D_L15_0025A1F4->state;

    if (params->first != 0) {
        if (self == params->first) {
            ((ControllerParams *)self->params)->status = 2;
            params->first = 0;
            return 1;
        }
        return 0;
    }
    if (params->second != 0 && state->canStartPart2) {
        if (self == params->second) {
            ((ControllerParams *)self->params)->status = 2;
            params->second = 0;
            return 1;
        }
    } else if (previous != 0) {
        return !(unsigned char)(previous->flags & 1);
    }
    return 0;
}
