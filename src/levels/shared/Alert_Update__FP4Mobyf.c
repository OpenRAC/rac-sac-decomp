/* Alert_Update__FP4Mobyf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets an alert frame that is three or more frames old and drops back to
 * mode 0 when the detection area is empty or nobody is alerted.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct AlertState {
    int alertFrame; /* 0x0 */
} AlertState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    AlertState *state; /* 0x58 */
} Moby;

extern unsigned int g_frameCount;

extern int Alert_InDetectArea__FP4Moby(Moby *self);
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *self, VEC3 *position);

void Alert_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    AlertState *state = self->state;

    if (state->alertFrame >= 0 && g_frameCount - state->alertFrame >= 3) {
        state->alertFrame = -1;
    }
    if (self->mode == 1) {
        if (!Alert_InDetectArea__FP4Moby(self) || !Alert_CheckAlerted__FP4MobyP4VEC3(self, 0)) {
            self->mode = 0;
        }
    }
}
