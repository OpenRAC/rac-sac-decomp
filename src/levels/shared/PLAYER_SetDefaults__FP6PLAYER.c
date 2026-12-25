/* PLAYER_SetDefaults__FP6PLAYER -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the control flags of the player back to their defaults. One flag takes over the
 * value of another before that one is cleared.
 */

typedef struct {
    char pad_000[0x16C];
    int unk_16C;
    char pad_170[0xF4];
    unsigned int flags_00 : 5; /* 0x264 */
    unsigned int flag_05 : 1;
    unsigned int flag_06 : 1;
    unsigned int flag_07 : 1;
    unsigned int flag_08 : 1;
    unsigned int flags_09 : 3;
    unsigned int flag_12 : 1;
    unsigned int flags_13 : 14;
    unsigned int flag_27 : 1;
    unsigned int flags_28 : 4;
    char pad_268[0x124];
    unsigned char cameraMoving; /* 0x38C */
} PLAYER;

void PLAYER_SetDefaults__FP6PLAYER(PLAYER *self)
{
    self->flag_05 = 0;
    self->flag_07 = 0;
    self->flag_06 = 0;
    self->cameraMoving = 0;
    self->unk_16C = 0;
    self->flag_27 = self->flag_08;
    self->flag_08 = 0;
    self->flag_12 = 0;
}
