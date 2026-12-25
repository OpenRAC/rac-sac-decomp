/* Begin__17NinjaBigKnockback -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the big knockback animation and the common knockback, and resets the
 * byte at 0x45 of the state.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaBigKnockback {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x3D];
    unsigned char field_45;                 /* 0x45 */
} NinjaBigKnockback;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);
extern void Begin__14BasicKnockback(NinjaBigKnockback *self);

void Begin__17NinjaBigKnockback(NinjaBigKnockback *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 5, 0.125f, 0, 1, 0.0f);
    Begin__14BasicKnockback(self);
    self->field_45 = 0xFF;
}
