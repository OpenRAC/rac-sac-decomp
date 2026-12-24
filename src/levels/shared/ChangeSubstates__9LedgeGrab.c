/* ChangeSubstates__9LedgeGrab -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of the ledge grab's requested substate, sets the playback
 * speed where the substate needs one, and records the substate as current.
 * As in the retail, substate 1 has an empty case of its own.
 */

typedef struct AnimLayer {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimLayer;

typedef struct Moby {
    char pad_00[0x48];
    AnimLayer *anim;                /* 0x48 */
} Moby;

typedef struct Player {
    char pad_000[0xB0];
    float unk_B0;                   /* 0x0B0 */
    char pad_0B4[0x260 - 0xB4];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x3BC - 0x264];
    unsigned int currentAnim;       /* 0x3BC */
} Player;

typedef struct LedgeGrabVars {
    char pad_00[0x10];
    int substate;                   /* 0x10 */
    int nextSubstate;               /* 0x14 */
} LedgeGrabVars;

typedef struct StateMachine {
    char pad_00[0x0C];
    LedgeGrabVars *vars;            /* 0x0C */
    Player *player;                 /* 0x10 */
} StateMachine;

typedef struct LedgeGrabParams {
    char pad_00[4];
    unsigned int hangAnim;          /* 0x04 */
    unsigned int leftAnim;          /* 0x08 */
    unsigned int rightAnim;         /* 0x0C */
    unsigned int climbAnim;         /* 0x10 */
    unsigned int jumpAnim;          /* 0x14 */
    float unk_18;                   /* 0x18 */
} LedgeGrabParams;

typedef struct LedgeGrab {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x30];
    LedgeGrabParams *params;        /* 0x38 */
} LedgeGrab;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void PlayAnim(Player *player, unsigned int anim, float blend, int restart)
{
    player->currentAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, restart, 1, 0.0f);
}

void ChangeSubstates__9LedgeGrab(LedgeGrab *self)
{
    StateMachine *machine = self->machine;
    LedgeGrabVars *vars = machine->vars;

    if (vars->substate != vars->nextSubstate) {
        Player *player = machine->player;

        switch (vars->nextSubstate) {
        case 1:
            break;
        case 2:
            PlayAnim(player, self->params->hangAnim, 0.2f, 0);
            break;
        case 3:
            PlayAnim(player, self->params->rightAnim, 0.2f, 0);
            player->moby->anim->speed = 1.5f;
            break;
        case 4:
            PlayAnim(player, self->params->leftAnim, 0.2f, 0);
            player->moby->anim->speed = 1.5f;
            break;
        case 5:
            PlayAnim(player, self->params->climbAnim, 0.1f, 0);
            player->moby->anim->speed = 0.5f;
            break;
        case 6:
            player->unk_B0 = self->params->unk_18;
            PlayAnim(player, self->params->jumpAnim, 0.2f, 1);
            break;
        }
        vars->substate = vars->nextSubstate;
    }
}
