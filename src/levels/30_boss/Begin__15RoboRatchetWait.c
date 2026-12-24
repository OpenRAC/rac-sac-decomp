/* Begin__15RoboRatchetWait -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the wait state with a random duration of 90 to 149 frames.
 */

typedef struct WaitData {
    int frame; /* 0x00 */
    int duration; /* 0x04 */
    int field_08; /* 0x08 */
    unsigned char field_0C; /* 0x0C */
} WaitData;

typedef struct StateMachine {
    char pad_00[0xC];
    WaitData *data; /* 0x0C */
} StateMachine;

typedef struct RoboRatchetWait {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} RoboRatchetWait;

extern int rand(void);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void Begin__15RoboRatchetWait(RoboRatchetWait *self)
{
    WaitData *data = self->machine->data;

    data->duration = RandomInt(60) + 90;
    data->frame = 0;
    data->field_08 = 0;
    data->field_0C = 0;
}
