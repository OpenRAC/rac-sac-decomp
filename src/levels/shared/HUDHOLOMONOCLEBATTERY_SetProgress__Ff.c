/* HUDHOLOMONOCLEBATTERY_SetProgress__Ff -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets how full the holo-monocle battery bar is, clamped to 0..1.
 */

extern float D_L01_0026A60C;

void HUDHOLOMONOCLEBATTERY_SetProgress__Ff(float progress)
{
    D_L01_0026A60C = progress;
    if (D_L01_0026A60C > 1.0f) {
        D_L01_0026A60C = 1.0f;
    }
    if (D_L01_0026A60C < 0.0f) {
        D_L01_0026A60C = 0.0f;
    }
}
