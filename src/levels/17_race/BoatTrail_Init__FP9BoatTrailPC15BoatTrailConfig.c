/* Initialize the offset ribbon storage from the boat trail settings. */

struct BoatTrail;
struct RibbonSettings;

struct BoatTrailConfig {
    const struct RibbonSettings *ribbon;
};

extern int D_L17_1FABB0;
extern void RIBBON_CreateLinearVOffsetRibbonGroup__FP25RIBBON_LinearVOffsetGroupiPC21RIBBON_LinearSettings(
    struct BoatTrail *trail, int capacity, const struct RibbonSettings *settings);

void BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(
    struct BoatTrail *trail, const struct BoatTrailConfig *config)
{
    RIBBON_CreateLinearVOffsetRibbonGroup__FP25RIBBON_LinearVOffsetGroupiPC21RIBBON_LinearSettings(
        trail, D_L17_1FABB0, config->ribbon);
}
