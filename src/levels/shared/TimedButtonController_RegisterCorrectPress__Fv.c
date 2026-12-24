/* TimedButtonController_RegisterCorrectPress__Fv -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts a correct press, raises the multiplier with the streak and adds the
 * points, which also scroll away as a text.
 */

extern unsigned int D_L02_00348E58;
extern unsigned int D_L02_00348E5C;
extern int D_L02_0034942C;
extern int D_L02_00349410;
extern int D_L02_00349418;
extern float D_L02_0034941C;
extern unsigned int D_L02_00349420;
extern int D_L02_00349414;
extern const char D_L02_00248740[];
extern int sprintf(char *out, const char *format, ...);
extern void TimedButtonController_AddScrollingTextNode__FPc(char *text);

static __inline__ int Min(int value, unsigned int limit)
{
    return value > limit ? limit : value;
}

void TimedButtonController_RegisterCorrectPress__Fv(void)
{
    char text[16];
    int multiplier;
    float points;

    D_L02_00348E58++;
    D_L02_0034942C++;
    D_L02_00348E5C++;
    D_L02_00349410++;
    multiplier = D_L02_00349410 / 4 + 1;
    multiplier = Min(multiplier, 20);
    if (D_L02_00349418 != multiplier) {
        D_L02_0034941C = 0.0f;
        D_L02_00349420 = 0xFF00FF00;
    }
    D_L02_00349418 = multiplier;
    points = multiplier * 100.0f;
    D_L02_00349414 += (int)points;
    sprintf(text, D_L02_00248740, (unsigned int)points);
    TimedButtonController_AddScrollingTextNode__FPc(text);
}
