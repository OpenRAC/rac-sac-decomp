/* Begin__11NinjaDefend -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the defence of the ninja: stores 2.0 in the first field of
 * its data, clears the vanished flag and plays its animation.
 */

typedef struct Moby Moby;

typedef struct NinjaDefendData {
    float field_00;                         /* 0x00 */
    unsigned char vanished;                 /* 0x04 */
} NinjaDefendData;


typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaDefendData *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct NinjaDefend {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaDefend;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

void Begin__11NinjaDefend(NinjaDefend *self)
{
    NinjaDefendData *data = self->machine->data;

    data->field_00 = 2.0f;
    data->vanished = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 8, 0.125f, 0, 1, 0.0f);
}
