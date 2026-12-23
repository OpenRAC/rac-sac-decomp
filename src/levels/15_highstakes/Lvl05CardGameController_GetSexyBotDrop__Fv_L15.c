/* Lvl05CardGameController_GetSexyBotDrop__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns where the sexy bot card is dropped, setting the table up first if needed.
 */

typedef struct CardDrop {
    float m[4][4];
} CardDrop;

typedef struct CardGameVars {
    char pad_00[0x6C];
    CardDrop clankDrop;         /* 0x6C */
    CardDrop arabDrop;          /* 0xAC */
    CardDrop sexyBotDrop;       /* 0xEC */
    CardDrop russianDrop;       /* 0x12C */
    char pad_16C[0xC];
    unsigned char isSetup;      /* 0x178 */
} CardGameVars;

typedef struct Moby {
    char pad_00[0x58];
    CardGameVars *vars;         /* 0x58 */
} Moby;

extern Moby *D_L15_0025A1F4;

extern void Lvl05CardGameController_Setup__Fv(void);

CardDrop *Lvl05CardGameController_GetSexyBotDrop__Fv(void)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;

    if (!vars->isSetup)
        Lvl05CardGameController_Setup__Fv();
    return &vars->sexyBotDrop;
}
