/* Begin__18SentryTurret02Turn -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the turret's turn from its beginning and blends in the turning animation.
 */

typedef struct Moby Moby;

/* What the turn keeps while it lasts. */
typedef struct {
    float time;            /* 0x00 */
    unsigned char turning; /* 0x04 */
} TurnData;

typedef struct {
    char pad_00[0xC];
    TurnData *data; /* 0x0C */
    Moby *moby;     /* 0x10 */
} StateMachine;

typedef struct {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} SentryTurret02Turn;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__18SentryTurret02Turn(SentryTurret02Turn *self)
{
    TurnData *data = self->machine->data;

    data->time = 0.0f;
    data->turning = 1;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 2, 0.125f, 0, 1, data->time);
}
