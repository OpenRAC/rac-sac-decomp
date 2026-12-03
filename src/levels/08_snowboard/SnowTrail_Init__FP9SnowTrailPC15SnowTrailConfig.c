/* Initialize the ribbon storage from the snow trail settings. */

struct SnowTrail;
struct RibbonSettings;

struct SnowTrailConfig {
    const struct RibbonSettings *ribbon;
};

extern int D_L08_1F08C4;
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    struct SnowTrail *trail, int capacity, const struct RibbonSettings *settings);

void SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(
    struct SnowTrail *trail, const struct SnowTrailConfig *config)
{
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
        trail, D_L08_1F08C4, config->ribbon);
}
