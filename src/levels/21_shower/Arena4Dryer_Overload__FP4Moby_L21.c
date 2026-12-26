/* Arena4Dryer_Overload__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Overloads the dryer: its crank bolt is finished for good, and a player who
 * is still turning that bolt is taken off it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Tie;

typedef struct DryerParams {
    Moby *bolt;                 /* 0x00 */
    Tie *tie;                   /* 0x04 */
    void *unk_08;               /* 0x08 */
} DryerParams;

typedef struct DryerState {
    VEC3 home;                  /* 0x00 */
    float height;               /* 0x0C */
    Moby *enemies[12];          /* 0x10 */
    float heights[12];          /* 0x40 */
    float radii[12];            /* 0x70 */
    float angles[12];           /* 0xA0 */
    unsigned int enemyCount;    /* 0xD0 */
    unsigned int suckedCount;   /* 0xD4 */
    float emitCount;            /* 0xD8 */
    unsigned int burnSound;     /* 0xDC */
    unsigned char deactivated;  /* 0xE0 */
} DryerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    DryerParams *params;        /* 0x54 */
    DryerState *state;          /* 0x58 */
};

typedef struct PLAYER {
    char pad_000[0xAB6];
    short unk_AB6;              /* 0xAB6 */
} PLAYER;

#define DRYER_OVERLOADED 9

extern PLAYER *g_pActivePlayer;
extern void BoltCrankBolt_Completed__FP4Mobyb(Moby *bolt, int disable);
extern int RATCHET_IsBoltcranking__Fv(void);
extern Moby *RATCHET_GetBoltcrankingMoby__Fv(void);

void Arena4Dryer_Overload__FP4Moby(Moby *self)
{
    DryerParams *params = self->params;

    self->mode = DRYER_OVERLOADED;
    BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
    if (RATCHET_IsBoltcranking__Fv() && RATCHET_GetBoltcrankingMoby__Fv() == params->bolt)
        g_pActivePlayer->unk_AB6 = 0;
}
