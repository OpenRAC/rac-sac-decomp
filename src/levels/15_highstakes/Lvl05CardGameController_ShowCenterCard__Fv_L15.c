/* Lvl05CardGameController_ShowCenterCard__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns up the card in the centre of the table and plays its sound.
 * The sound handle that the call returns is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct CardGameVars {
    char pad_00[0x60];
    Moby *centerCard;   /* 0x60 */
} CardGameVars;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;           /* 0x30 */
    char pad_3C[9];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    CardGameVars *vars; /* 0x58 */
    char pad_5C[0x14];
    int timer;          /* 0x70 */
};

extern Moby *D_L15_0025A1F4;
extern SOUND_ASSET_HANDLE D_L15_0039B0C0[8];

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos,
    float volume, float pitch, int flag, float a, float b, float c);

void Lvl05CardGameController_ShowCenterCard__Fv(void)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;

    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0[5], &vars->centerCard->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->centerCard->mode = 9;
    vars->centerCard->timer = 0;
}
