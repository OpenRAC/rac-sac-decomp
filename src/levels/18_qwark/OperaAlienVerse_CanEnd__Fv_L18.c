/* OperaAlienVerse_CanEnd__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the alien verse is over: the opera is in mode 2 and no enemy is
 * left. The laser Qwark is stopped at that moment.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern Moby *D_L18_002141D0;
extern int OperaController_AnyEnemiesAlive__Fv(void);
extern void OperaLaserQwark_Stop__Fv(void);

int OperaAlienVerse_CanEnd__Fv(void)
{
    if (D_L18_002141D0->mode == 2 && !OperaController_AnyEnemiesAlive__Fv()) {
        OperaLaserQwark_Stop__Fv();
        return 1;
    }
    return 0;
}
