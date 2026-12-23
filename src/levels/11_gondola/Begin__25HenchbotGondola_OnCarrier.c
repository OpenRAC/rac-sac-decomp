/* Begin__25HenchbotGondola_OnCarrier -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the on-carrier state: clears the state's transient data and sets
 * three flag bits of the owning moby.
 */

typedef struct OnCarrierData {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    int field_18;                   /* 0x18 */
    int field_1C;                   /* 0x1C */
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
} OnCarrierData;

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    OnCarrierData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

void Begin__25HenchbotGondola_OnCarrier(State *self)
{
    OnCarrierData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->field_14 = 0;
    moby->flags |= 0x430;
    data->field_18 = 0;
    data->field_20 = 0;
    data->field_0C = 0;
    data->field_10 = 0;
    data->field_1C = 0;
    data->field_24 = 0;
    data->field_00 = 0;
    data->field_04 = 0;
    data->field_08 = 0;
}
