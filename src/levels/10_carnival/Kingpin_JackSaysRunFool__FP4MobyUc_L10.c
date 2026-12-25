/* Kingpin_JackSaysRunFool__FP4MobyUc -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the kingpin which node Jack has reached, when he is following Jack.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct KingpinVars {
    char pad_00[0xEC];
    State *current;                 /* 0xEC */
    char pad_F0[0x44];
    State followJack;               /* 0x134 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern void SetJackNode__23KingpinState_FollowJackUc(State *self, unsigned char node);

void Kingpin_JackSaysRunFool__FP4MobyUc(Moby *self, unsigned char node)
{
    KingpinVars *vars = self->vars;

    if (vars->current == &vars->followJack)
        SetJackNode__23KingpinState_FollowJackUc(vars->current, node);
}
