/* OperaLeakVerse_CanEnd__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when the leak verse is in its running state and no opera
 * enemy is left alive, 0 otherwise.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern Moby *D_L18_00214264;
extern int OperaController_AnyEnemiesAlive__Fv(void);

int OperaLeakVerse_CanEnd__Fv(void)
{
    if (D_L18_00214264->mode == 2 && !OperaController_AnyEnemiesAlive__Fv())
        return 1;
    return 0;
}
