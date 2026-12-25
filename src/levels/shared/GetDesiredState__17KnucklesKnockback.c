/* GetDesiredState__17KnucklesKnockback -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the knockback active until it has finished, or for good when the hit
 * was deadly; otherwise the state machine makes its default choice.
 */

typedef struct StateMachine {
    char pad_00[0x4];
    void *current; /* 0x04 */
} StateMachine;

typedef struct KnucklesKnockback {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
    char pad_08[0x30];
    unsigned char finished; /* 0x38 */
    unsigned char killed; /* 0x39 */
} KnucklesKnockback;

extern void *GetDesiredStateDefault__12StateMachine(StateMachine *self);

void *GetDesiredState__17KnucklesKnockback(KnucklesKnockback *self)
{
    if (self->machine->current == self && (!self->finished || self->killed)) {
        return self;
    }
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
