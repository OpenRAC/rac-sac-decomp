/* GRINDRAIL_ExitState__FP7RATCHET -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the grindrail state: selects controller context 2, stops the rail
 * positional sound if one is playing, and clears the stored sound handle.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_056D20.c.
 */

typedef struct SND_Positional SND_Positional;

typedef struct RATCHET {
    char pad[0xD64];
    SND_Positional *railSound;   /* 0xD64 */
} RATCHET;

extern void CONTROLLER_SetActiveContext__FUi(unsigned int ctx);
extern void GrindrailController_StopSound__FP14SND_Positional(SND_Positional *snd);

void GRINDRAIL_ExitState__FP7RATCHET(RATCHET *self)
{
    CONTROLLER_SetActiveContext__FUi(2);
    if (self->railSound != 0) {
        GrindrailController_StopSound__FP14SND_Positional(self->railSound);
        self->railSound = 0;
    }
}
