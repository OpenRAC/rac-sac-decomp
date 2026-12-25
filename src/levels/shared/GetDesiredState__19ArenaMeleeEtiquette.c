/* GetDesiredState__19ArenaMeleeEtiquette -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the attack chosen earlier once the owner is ready for it, and the state
 * machine's default state until then.
 */

typedef struct State State;

typedef struct StateOwner {
    unsigned char move;             /* 0x00 */
    unsigned char ready;            /* 0x01 */
} StateOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    StateOwner *owner;              /* 0x0C */
} StateMachine;

typedef struct ArenaMeleeEtiquette {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x14];
    State *nextAttack;              /* 0x1C */
} ArenaMeleeEtiquette;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__19ArenaMeleeEtiquette(ArenaMeleeEtiquette *self)
{
    if (self->machine->owner->ready == 1)
        return self->nextAttack;
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
