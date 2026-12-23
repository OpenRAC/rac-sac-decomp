/* Lvl05CardGameController_Init__FP4Moby -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the card game, resets its state and starts the sounds of the four
 * places at the table.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;     /* 0x00 */
    VEC4 up;        /* 0x10 */
    VEC4 fwd;       /* 0x20 */
    VEC4 pos;       /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct TieLink TieLink;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct CardGameParams {
    Moby *opponent;         /* 0x00 */
    Moby *wideCam;          /* 0x04 */
    Moby *tableCam;         /* 0x08 */
    Moby *link_0C;          /* 0x0C */
    Moby *places[4];        /* 0x10 */
    TieLink *ties[5];       /* 0x20 */
    Moby *link_34;          /* 0x34 */
    Moby *link_38;          /* 0x38 */
} CardGameParams;

typedef struct CardGameVars {
    int unk_00;             /* 0x00 */
    unsigned int seat;      /* 0x04 */
    float camAngle;         /* 0x08 */
    float camSpeed;         /* 0x0C */
    int cards;              /* 0x10 */
    char pad_14[0x4C];
    int unk_60;             /* 0x60 */
    unsigned char unk_64;   /* 0x64 */
    int unk_68;             /* 0x68 */
    MATRIX4 seats[4];       /* 0x6C */
    VEC3 center;            /* 0x16C */
    unsigned char seatsReady;   /* 0x178 */
    unsigned char slowCam;  /* 0x179 */
    unsigned char hideHud;  /* 0x17A */
    int sounds[4];          /* 0x17C */
    SoundHandle voice;      /* 0x18C */
} CardGameVars;

struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    CardGameParams *params; /* 0x54 */
    CardGameVars *vars;     /* 0x58 */
};

extern Moby *D_L15_0025A1F4;
extern SOUND_ASSET_HANDLE D_L15_0039B0F0;
extern SoundHandle G_invalidSoundHandle;
extern unsigned char g_skillPointTempData[];

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(Moby **link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink **link);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ void VEC3_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Lvl05CardGameController_Init__FP4Moby(Moby *self)
{
    CardGameParams *params = self->params;
    CardGameVars *vars = self->vars;
    int i;

    D_L15_0025A1F4 = self;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->opponent, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->wideCam, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->tableCam, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_0C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->places[0], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->places[1], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->places[2], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->places[3], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_34, 0);
    params->link_34->mode = 1;
    for (i = 0; i < 5; i++)
        MOBY_InitTieLink__FP7TieLink(&params->ties[i]);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_38, 0);

    vars->unk_00 = 0;
    vars->seat = 2;
    vars->camAngle = 0.0f;
    vars->camSpeed = 0.0f;
    vars->unk_64 = 0;
    vars->cards = 0;
    vars->unk_60 = 0;
    vars->unk_68 = 0;
    vars->seatsReady = 0;
    VEC3_Copy(&vars->center, (VEC3 *)&params->places[0]->matrix.pos);
    vars->center.y += 0.1f;
    vars->slowCam = 0;
    vars->hideHud = 1;
    vars->sounds[0] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0F0, (VEC3 *)&params->places[0]->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->sounds[1] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0F0, (VEC3 *)&params->places[1]->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->sounds[2] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0F0, (VEC3 *)&params->places[2]->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->sounds[3] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0F0, (VEC3 *)&params->places[3]->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    vars->voice = G_invalidSoundHandle;
    if (!GLOBAL_GetFlagBit__FUiUc(27, 5) && g_skillPointTempData[13] != 0x80)
        g_skillPointTempData[13] = 1;
    return 1;
}
