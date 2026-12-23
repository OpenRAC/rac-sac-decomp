/* Lvl07Elevator_StartMoving__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the elevator moving: records the event in the save flags, starts the
 * motor sound and shakes the camera.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ElevatorState {
    char pad_00[0x24];
    int moveSound;                          /* 0x24 */
} ElevatorState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    ElevatorState *state;                   /* 0x58 */
} Moby;

extern char D_L19_003BF048[];
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const void *sound, float volume, float pitch, int loop, float distance, unsigned char channel, int flag);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float a, float b, float c, float d, float e, float f);

void Lvl07Elevator_StartMoving__FP4Moby(Moby *self)
{
    ElevatorState *state = self->state;

    self->mode = 1;
    GLOBAL_SetFlagBit__FUiUcUc(0xB3, 1, 0);
    state->moveSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L19_003BF048, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&self->pos, 400.0f, 1600.0f, 100.0f, 4.0f, 6.0f, 1.2f);
}
