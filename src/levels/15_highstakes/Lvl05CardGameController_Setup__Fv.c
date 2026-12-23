/* Lvl05CardGameController_Setup__Fv -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores where the four players of the card game stand, all at the height of the table,
 * and marks the seats as ready.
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

typedef struct CardGameVars {
    char pad_00[0x6C];
    MATRIX4 clankSeat;      /* 0x6C */
    MATRIX4 arabSeat;       /* 0xAC */
    MATRIX4 sexyBotSeat;    /* 0xEC */
    MATRIX4 russianSeat;    /* 0x12C */
    char pad_16C[0xC];
    unsigned char seatsReady;   /* 0x178 */
} CardGameVars;

struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x18];
    CardGameVars *vars;     /* 0x58 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern Moby *D_L15_0025A1F4;

extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern Moby *SexyBot_GetInstance__Fv(void);

void Lvl05CardGameController_Setup__Fv(void)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;

    vars->clankSeat = g_pActivePlayer->moby->matrix;
    vars->clankSeat.pos.y = 3.0f;
    vars->arabSeat = ArabRussian_ArabGetInstance__Fv()->matrix;
    vars->arabSeat.pos.y = 3.0f;
    vars->sexyBotSeat = SexyBot_GetInstance__Fv()->matrix;
    vars->sexyBotSeat.pos.y = 3.0f;
    vars->russianSeat = ArabRussian_RussianGetInstance__Fv()->matrix;
    vars->russianSeat.pos.y = 3.0f;
    vars->seatsReady = 1;
}
