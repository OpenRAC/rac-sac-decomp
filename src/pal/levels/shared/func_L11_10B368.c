/* func_L11_10B368 -- 252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the screen black until the timer runs out, then hands control from one
 * of the two player characters to the other.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct SwitchParams {
    Moby *first;                    /* 0x00 */
    Moby *second;                   /* 0x04 */
    char pad_08[0x18];
    const void *secondStart;        /* 0x20 */
    const void *firstStart;         /* 0x24 */
} SwitchParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    SwitchParams *params;           /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha,
                                            unsigned char layer, unsigned char frames, int force);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void SetPlayer__FP4Moby(Moby *moby);

void func_L11_10B368(Moby *self)
{
    FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 25, 32, 2, 0);
    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        SwitchParams *params;
        Moby *first;
        Moby *current;

        self->mode = 2;
        self->timer = 10.0f;
        CONTROLLER_SetActiveContext__FUi(0);
        params = self->params;
        first = params->first;
        current = g_pActivePlayer->moby;
        if (current == first) {
            Moby *second = params->second;

            if (params->secondStart != 0)
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(MOBY_GetOwner__FPC4Moby(second), params->secondStart);
            SetPlayer__FP4Moby(second);
        } else if (current == params->second) {
            if (params->secondStart != 0)
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(MOBY_GetOwner__FPC4Moby(first), params->firstStart);
            SetPlayer__FP4Moby(first);
        }
    }
}
