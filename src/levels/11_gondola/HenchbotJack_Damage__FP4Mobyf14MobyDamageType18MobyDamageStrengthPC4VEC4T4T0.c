/* HenchbotJack_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage from the health of the henchbot and starts its death or its hit
 * reaction. Returns what the hit did: 0 or 1 nothing, 2 hurt, 3 killed.
 */

typedef struct State {
    struct State *next;             /* 0x00 */
    struct State *previous;         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct VEC4 VEC4;

typedef struct HenchbotJackContent {
    float health;                   /* 0x00 */
    char pad_04[0x8C];
    StateMachine machine;           /* 0x90 */
    char pad_A4[0x48];
    State unk_EC;                   /* 0xEC */
    State getHit;                   /* 0xF8 */
    char pad_104[0xC];
    State death;                    /* 0x110 */
} HenchbotJackContent;

typedef struct Moby {
    char pad_00[0x58];
    HenchbotJackContent *content;   /* 0x58 */
} Moby;

extern void MOBY_VaporizeMoby__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartLaunch__17HenchbotJackDeathPC4VEC4T1P4Moby(State *self, const VEC4 *direction,
    const VEC4 *point, Moby *source);
extern int CanActivate__11BasicGetHit(State *self);

int HenchbotJack_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self,
    float damage, int type, int strength, const VEC4 *direction, const VEC4 *point, Moby *source)
{
    HenchbotJackContent *content = self->content;
    StateMachine *machine = &content->machine;

    if (machine->current == &content->unk_EC)
        return 1;
    if (type == 9) {
        MOBY_VaporizeMoby__FP4Moby(self);
        return 3;
    }
    content->health -= damage;
    if (machine->current == &content->death)
        return 0;
    if (content->health <= 0.0f) {
        SetActiveState__12StateMachineP5State(machine, &content->death);
        StartLaunch__17HenchbotJackDeathPC4VEC4T1P4Moby(&content->death, direction, point, source);
        return 3;
    }
    if (!CanActivate__11BasicGetHit(&content->getHit))
        return 0;
    SetActiveState__12StateMachineP5State(machine, &content->getHit);
    return 2;
}
