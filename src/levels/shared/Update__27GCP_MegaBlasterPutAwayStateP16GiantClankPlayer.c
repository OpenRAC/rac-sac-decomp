/* Update__27GCP_MegaBlasterPutAwayStateP16GiantClankPlayer -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves for state 2 when the stick is pushed while button 0x80 is held, for
 * state 0 once the blaster is back in its first phase, and stays otherwise.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;    /* 0x46 */
};

typedef struct GiantClankPlayer {
    char pad_000[0x264];
    unsigned int flags;             /* 0x264 */
    char pad_268[0x14C];
    Moby *blaster;                  /* 0x3B4 */
    char pad_3B8[0x780];
    unsigned int buttons;           /* 0xB38 */
    float stickLength;              /* 0xB3C */
} GiantClankPlayer;

int Update__27GCP_MegaBlasterPutAwayStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    int next;

    player->flags |= 2;
    if ((player->buttons & 0x80) && player->stickLength > 0.0001f) {
        return 2;
    }
    next = -1;
    if (player->blaster->phase == 0) {
        next = 0;
    }
    return next;
}
