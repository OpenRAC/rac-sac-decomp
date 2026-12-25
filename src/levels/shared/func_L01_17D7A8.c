/* func_L01_17D7A8 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the player's control flags to their default state.
 */

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int flag_00 : 1;                             /* 0x264 */
    unsigned int flag_01 : 1;
    unsigned int flags_02 : 13;
    unsigned int flag_15 : 1;
    unsigned int flag_16 : 1;
    unsigned int flag_17 : 1;
    unsigned int flags_18 : 4;
    unsigned int flag_22 : 1;
    unsigned int flags_23 : 5;
    unsigned int flag_28 : 1;
    unsigned int flag_29 : 1;
    unsigned int flag_30 : 1;
    unsigned int flag_31 : 1;
    unsigned int flag_32 : 1;                             /* 0x268 */
    unsigned int flag_33 : 1;
    unsigned int flag_34 : 1;
    unsigned int flags_35 : 29;
} PLAYER;

void func_L01_17D7A8(PLAYER *self)
{
    self->flag_01 = 0;
    self->flag_00 = 1;
    self->flag_16 = 0;
    self->flag_17 = 0;
    self->flag_15 = 1;
    self->flag_22 = 0;
    self->flag_28 = 1;
    self->flag_29 = 0;
    self->flag_31 = 0;
    self->flag_32 = 0;
    self->flag_34 = 1;
}
