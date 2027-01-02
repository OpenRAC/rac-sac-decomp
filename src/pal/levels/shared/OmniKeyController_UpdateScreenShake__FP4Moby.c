/* OmniKeyController_UpdateScreenShake__FP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shakes the board while the shake counter runs: each frame moves it along one
 * random axis, to the side opposite to the last one, less and less far.
 */

typedef struct OmniKeyState {
    char pad_000[0xAC0];
    int shakeFrames;            /* 0xAC0 */
    float unk_AC4;              /* 0xAC4 */
    float shakeX;               /* 0xAC8 */
    float shakeY;               /* 0xACC */
    int shakeCount;             /* 0xAD0 */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x58];
    OmniKeyState *state;        /* 0x58 */
} Moby;

extern int rand(void);

void OmniKeyController_UpdateScreenShake__FP4Moby(Moby *self)
{
    OmniKeyState *state = self->state;

    if (state->shakeFrames > 0) {
        float amount = (float)state->shakeFrames / 25.0f * 5.0f;
        float pick = (float)rand() * 4.65661287e-10f;

        if (pick < 0.25f) {
            if (state->shakeX > 0.0f)
                state->shakeX = -amount;
            else
                state->shakeX = amount;
            state->shakeY = 0.0f;
        } else if (pick < 0.5f) {
            if (state->shakeY > 0.0f)
                state->shakeY = -amount;
            else
                state->shakeY = amount;
            state->shakeX = 0.0f;
        } else if (pick < 0.75f) {
            if (state->shakeX < 0.0f)
                state->shakeX = amount;
            else
                state->shakeX = -amount;
            state->shakeY = 0.0f;
        } else {
            if (state->shakeY < 0.0f)
                state->shakeY = amount;
            else
                state->shakeY = -amount;
            state->shakeX = 0.0f;
        }
        if (--state->shakeFrames == 0)
            state->shakeCount = 0;
        else
            state->shakeCount++;
    } else {
        state->shakeX = 0.0f;
        state->shakeY = 0.0f;
    }
}
