/* Lvl05CardGameController_ReturnFromArena__Fv -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the card table back after the arena: sets the mode of the object linked at 0x34
 * to 1, stops the music, starts the sounds of the four seats and of the table and sets the
 * flag at 0x17A.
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
    char pad_20[0x14];
    Moby *link_34;          /* 0x34 */
} CardGameParams;

typedef struct CardGameVars {
    char pad_00[0x17A];
    unsigned char unk_17A;     /* 0x17A */
    char pad_17B;
    unsigned int seatSound[4]; /* 0x17C */
    unsigned int tableSound;   /* 0x18C */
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
extern SOUND_ASSET_HANDLE D_L15_0039B0C0[8];

extern void LevelMusic_StopCurrent__FUi(unsigned int fade);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos,
    float volume, float pitch, int flag, float a, float b, float c);

void Lvl05CardGameController_ReturnFromArena__Fv(void)
{
    CardGameParams *params = D_L15_0025A1F4->params;
    CardGameVars *vars = D_L15_0025A1F4->vars;

    params->link_34->mode = 1;
    LevelMusic_StopCurrent__FUi(0);
    vars->seatSound[0] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0[6], &params->seats[0]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->seatSound[1] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0[6], &params->seats[1]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->seatSound[2] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0[6], &params->seats[2]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->seatSound[3] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0[6], &params->seats[3]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->tableSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0[4], &params->seats[0]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->unk_17A = 1;
}
