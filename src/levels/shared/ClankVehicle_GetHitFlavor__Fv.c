/* ClankVehicle_GetHitFlavor__Fv -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a help text when the vehicle is hit: first the hint on evasive moves, later,
 * except in level 8 and only one time in ten, a remark on the hit.
 * The results of both calls that show a text are not used.
 */

extern int G_levelId;
extern const char D_L08_00224018[];
extern const char D_L08_00224030[];

extern int rand(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);

static __inline__ float Random01(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ int Chance(float probability)
{
    return Random01() <= probability;
}

/* Draws a random number and tells whether an event of this probability happens. */
#define ROLL_CHANCE(happens, probability) \
    do { \
        (happens) = Chance(probability); \
    } while (0)

void ClankVehicle_GetHitFlavor__Fv(void)
{
    if (HUDHELP_IsHelpShowing__Fv())
        return;
    HUDHELP_showHelp__FPCciUibT3(D_L08_00224018, -0x196, 0xFFFFFFFF, 0, 0);
    if (!HUDHELP_IsHelpShowingWith__Fi(-0x196) && G_levelId != 8) {
        unsigned char lucky;

        ROLL_CHANCE(lucky, 0.1f);
        if (lucky)
            HUDHELP_showHelp__FPCciUibT3(D_L08_00224030, -0x198, 0xFFFFFFFF, 0, 0);
    }
}
