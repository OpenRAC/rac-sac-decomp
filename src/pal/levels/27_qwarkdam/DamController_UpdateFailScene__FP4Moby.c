/* DamController_UpdateFailScene__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the scene of the breaking dam: the leaks burst after a moment, then the
 * screen fades out and the level restarts.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    char pad_58[0x18];
    float timer;                    /* 0x70 */
} Moby;

extern void DamLeak_Burst__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer,
                                            unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);

void DamController_UpdateFailScene__FP4Moby(Moby *self)
{
    if (self->phase == 0) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.75f) {
            DamLeak_Burst__Fv();
            self->phase = 1;
            self->timer = 0.0f;
        }
    } else if (self->phase == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.0f) {
            self->phase = 2;
            self->timer = 0.0f;
        }
    } else if (self->phase == 2) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            LEVEL_RequestRestart__Fv();
        }
    }
}
