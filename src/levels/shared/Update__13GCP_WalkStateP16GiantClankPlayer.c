/* Update__13GCP_WalkStateP16GiantClankPlayer -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes a 28-byte block of the player from one of two tables, sets a
 * flag bit, and returns a state code from the player's timers and flags.
 */

typedef struct GCPlayerWalkBlock {
    int words[7];
} GCPlayerWalkBlock;

typedef struct GiantClankPlayer {
    char pad_000[0x264];
    int flags_264;              /* 0x264 */
    char pad_268[0x3B4 - 0x268];
    int field_3B4;              /* 0x3B4 */
    char pad_3B8[0xAE4 - 0x3B8];
    float f_AE4;                /* 0xAE4 */
    char pad_AE8[0xAEF - 0xAE8];
    unsigned char in_cover_flag; /* 0xAEF */
    char pad_AF0[0xB38 - 0xAF0];
    unsigned int flags_B38;     /* 0xB38 */
    float f_B3C;                /* 0xB3C */
    char pad_B40[0xB70 - 0xB40];
    GCPlayerWalkBlock block_B70; /* 0xB70 */
} GiantClankPlayer;

extern float fabsf(float);
extern int GCP_InGearsOfWarStyleCoverArea__FP16GiantClankPlayer(GiantClankPlayer *player);
extern GCPlayerWalkBlock D_L05_00238178;
extern GCPlayerWalkBlock D_L05_00238158;

static __inline__ int IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

int Update__13GCP_WalkStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    if (player->in_cover_flag != 0 && GCP_InGearsOfWarStyleCoverArea__FP16GiantClankPlayer(player) != 0) {
        player->block_B70 = D_L05_00238178;
    } else {
        player->block_B70 = D_L05_00238158;
    }
    player->flags_264 |= 2;

    if ((player->flags_B38 & 0x80) && player->f_B3C > 0.0001f) {
        return 2;
    }
    if (player->flags_B38 & 0x20) {
        return 3;
    }
    if (player->flags_B38 & 0x10) {
        unsigned char near = IsNear(player->f_AE4, 1.0f);
        if (near) {
            return (player->field_3B4 != 0) ? 8 : 7;
        }
    }
    if (player->f_B3C < 0.0001f) {
        return 0;
    }
    return -1;
}
