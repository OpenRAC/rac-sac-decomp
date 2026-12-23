/* StartHang__25HenchbotGondola_OnCarrierP4MobyP4VEC3f -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts hanging from a carrier: remembers the carrier, the offset and the time,
 * clears two flags of the moby and blends to the hanging animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
} Moby;

typedef struct CarrierData {
    VEC3 offset;                    /* 0x00 */
    Moby *carrier;                  /* 0x0C */
    char pad_10[4];
    int hanging;                    /* 0x14 */
    char pad_18[0xC];
    float time;                     /* 0x24 */
} CarrierData;

typedef struct StateMachine {
    char pad_00[0xC];
    CarrierData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_OnCarrier {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_OnCarrier;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

void StartHang__25HenchbotGondola_OnCarrierP4MobyP4VEC3f(HenchbotGondola_OnCarrier *self, Moby *carrier,
                                                      VEC3 *offset, float time)
{
    StateMachine *machine = self->machine;
    CarrierData *data = machine->data;
    Moby *moby = machine->moby;

    data->carrier = carrier;
    data->time = time;
    data->hanging = 1;
    data->offset.x = offset->x;
    data->offset.y = offset->y;
    data->offset.z = offset->z;
    moby->flags &= ~0x20;
    moby->flags &= ~0x10;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
}
