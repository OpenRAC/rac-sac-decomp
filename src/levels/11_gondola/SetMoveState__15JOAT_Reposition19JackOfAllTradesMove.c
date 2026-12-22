/* SetMoveState__15JOAT_Reposition19JackOfAllTradesMove -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the move of the state, and starts the move from rest unless it only turns one
 * side step into the other.
 */

typedef struct JoatMove {
    int move;
} JoatMove;

typedef struct JoatVars {
    char pad0[0x1C];
    float speed;
    float accel;
    float turn;
} JoatVars;

typedef struct Moby {
    char pad0[0x54];
    JoatVars *vars;
} Moby;

typedef struct StateContext {
    char pad0[0xC];
    JoatMove *move;
    Moby *moby;
} StateContext;

typedef struct JOAT_Reposition {
    void *vtable;
    StateContext *context;
} JOAT_Reposition;

void SetMoveState__15JOAT_Reposition19JackOfAllTradesMove(JOAT_Reposition *self, int move)
{
    StateContext *context = self->context;
    JoatMove *current = context->move;
    JoatVars *vars = context->moby->vars;
    int restart;

    if (current->move == move)
        return;
    restart = 1;
    switch (move) {
    case 1:
    case 2:
    case 5:
        break;
    case 3:
        if (current->move == 4)
            restart = 0;
        break;
    case 4:
        if (current->move == 3)
            restart = 0;
        break;
    }
    if (restart) {

        vars->speed = 0.0f;
        vars->turn = 0.0f;    vars->accel = 0.0f;
    }
    current->move = move;
}
