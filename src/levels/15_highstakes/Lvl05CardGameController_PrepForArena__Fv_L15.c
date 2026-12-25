/* Lvl05CardGameController_PrepForArena__Fv -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the five sounds of the card table and sets the mode of the object at 0x34 of the
 * parameters to 0, before the game moves to the arena.
 */

typedef struct Moby Moby;

typedef struct CardGameParams {
    char pad_00[0x34];
    Moby *unk_34;           /* 0x34 */
} CardGameParams;

typedef struct CardGameVars {
    char pad_00[0x17A];
    unsigned char hideHud;     /* 0x17A */
    char pad_17B;
    unsigned int seatSound[4]; /* 0x17C */
    unsigned int tableSound;   /* 0x18C */
} CardGameVars;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    CardGameParams *params; /* 0x54 */
    CardGameVars *vars;     /* 0x58 */
};

extern Moby *D_L15_0025A1F4;

extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

void Lvl05CardGameController_PrepForArena__Fv(void)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;
    CardGameParams *params = D_L15_0025A1F4->params;

    SOUND_StopPositionalSound__FUib(vars->seatSound[0], 1);
    SOUND_StopPositionalSound__FUib(vars->seatSound[1], 1);
    SOUND_StopPositionalSound__FUib(vars->seatSound[2], 1);
    SOUND_StopPositionalSound__FUib(vars->seatSound[3], 1);
    SOUND_StopPositionalSound__FUib(vars->tableSound, 1);
    params->unk_34->mode = 0;
    vars->hideHud = 0;
}
