/* Begin__23HenchbotGondola_Explode -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the explode state: clears its timers, blends to the explode animation and
 * sets one flag of the moby.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;                              /* 0x64 */
} Moby;

typedef struct ExplodeData {
    float field_00;                         /* 0x00 */
    float field_04;                         /* 0x04 */
} ExplodeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ExplodeData *data;                      /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_Explode {
    int field_00;
    StateMachine *machine;                  /* 0x04 */
} HenchbotGondola_Explode;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Begin__23HenchbotGondola_Explode(HenchbotGondola_Explode *self)
{
    ExplodeData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->field_04 = 0.0f;
    data->field_00 = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 24, 0.1f, 0, 1, data->field_04);
    moby->flags |= 8;
}
