/* CanActivate__21StaticMidge_Celebrate -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While active the state may go on until its animation is done; otherwise it
 * needs time left on its timer.
 */

typedef struct AnimState {
    char pad_00[0x14];
    unsigned char done;    /* 0x14 */
} AnimState;

typedef struct StateMachine {
    char pad_00[4];
    void *current;         /* 0x04 */
    char pad_08[4];
    AnimState *anim;       /* 0x0C */
} StateMachine;

typedef struct StaticMidge_Celebrate {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
    char pad_08[0x10 - 0x08];
    float timer;           /* 0x10 */
} StaticMidge_Celebrate;

int CanActivate__21StaticMidge_Celebrate(StaticMidge_Celebrate *self)
{
    StateMachine *machine = self->machine;

    if (machine->current == self) {
        return machine->anim->done ^ 1;
    }
    return self->timer > 0.0f;
}
