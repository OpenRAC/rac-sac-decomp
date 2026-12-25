/* Lvl05CardGameController_DealCards__Fv -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sound of the table, deals a hand to each of the four seats and creates the
 * card in the centre of the table, in mode 0.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct CardGameParams {
    char pad_00[0x10];
    Moby *seats[4];         /* 0x10 */
} CardGameParams;

typedef struct CardGameVars {
    char pad_00[0x10];
    Moby *hands[4][5];      /* 0x10 */
    Moby *centerCard;       /* 0x60 */
    char pad_64[0x128];
    unsigned int tableSound; /* 0x18C */
} CardGameVars;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    CardGameParams *params; /* 0x54 */
    CardGameVars *vars;     /* 0x58 */
};

extern Moby *D_L15_0025A1F4;
extern SOUND_ASSET_HANDLE D_L15_0039B0E0;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos,
    float volume, float pitch, int flag, float a, float b, float c);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, unsigned char flags);
extern void Lvl05CardGameController_DealHand__FP4MobyPP4Moby(Moby *seat, Moby **hand);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);

void Lvl05CardGameController_DealCards__Fv(void)
{
    Moby *self = D_L15_0025A1F4;
    CardGameParams *params = self->params;
    CardGameVars *vars = self->vars;

    vars->tableSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0E0, &params->seats[0]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    Lvl05CardGameController_DealHand__FP4MobyPP4Moby(params->seats[0], vars->hands[0]);
    Lvl05CardGameController_DealHand__FP4MobyPP4Moby(params->seats[1], vars->hands[1]);
    Lvl05CardGameController_DealHand__FP4MobyPP4Moby(params->seats[2], vars->hands[2]);
    Lvl05CardGameController_DealHand__FP4MobyPP4Moby(params->seats[3], vars->hands[3]);
    vars->centerCard = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4E76E7E8, 0x4E76E7E8, self, 0);
    HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(vars->centerCard, 12);
    vars->centerCard->mode = 0;
}
