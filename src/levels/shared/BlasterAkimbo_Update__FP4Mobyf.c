/* BlasterAkimbo_Update__FP4Mobyf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the glow of the second blaster and draws its light and muzzle flash.
 */

typedef struct BlasterAkimboState {
    char pad_00[8];
    char light[0x24];               /* 0x08 */
    char glow[0x28];                /* 0x2C */
} BlasterAkimboState;

typedef struct Moby {
    char pad_00[0x58];
    BlasterAkimboState *state;      /* 0x58 */
} Moby;

extern void BlasterShared_HandleBlasterGlow__FP4MobyP15BlasterGlowVarsf(Moby *self, void *glow,
    float offset);
extern void BlasterShared_DrawLight__FP16BlasterLightVars(void *light);
extern void BlasterShared_DrawMuzzleFlash__FP4MobyP16BlasterLightVars(Moby *self, void *light);

void BlasterAkimbo_Update__FP4Mobyf(Moby *self, float dt)
{
    BlasterAkimboState *state = self->state;

    BlasterShared_HandleBlasterGlow__FP4MobyP15BlasterGlowVarsf(self, state->glow, 0.0f);
    BlasterShared_DrawLight__FP16BlasterLightVars(state->light);
    BlasterShared_DrawMuzzleFlash__FP4MobyP16BlasterLightVars(self, state->light);
}
