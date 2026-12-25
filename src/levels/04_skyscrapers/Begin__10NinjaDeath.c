/* Begin__10NinjaDeath -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the flag at 0x30 of the state data, always when the byte at 0x18 of the state
 * is set and otherwise about two times in three. Begins the common hit state, then
 * starts animation 5 if the flag is clear.
 */

typedef struct Moby Moby;

typedef struct NinjaDeathData {
    char pad_00[0x30];
    unsigned char field_30;                   /* 0x30 */
} NinjaDeathData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaDeathData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaDeath {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x10];
    unsigned char field_18;                 /* 0x18 */
} NinjaDeath;

extern int rand(void);
extern void Begin__11BasicGetHit(NinjaDeath *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

void Begin__10NinjaDeath(NinjaDeath *self)
{
    Moby *moby = self->machine->moby;
    NinjaDeathData *data = self->machine->data;

    data->field_30 = self->field_18 || rand() % 100 >= 33;
    Begin__11BasicGetHit(self);
    if (!data->field_30) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
    }
}
