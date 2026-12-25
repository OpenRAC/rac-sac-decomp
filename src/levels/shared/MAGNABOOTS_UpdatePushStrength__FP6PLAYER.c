/* MAGNABOOTS_UpdatePushStrength__FP6PLAYER -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the player's push strength towards its target.
 */

typedef struct EasedValue {
    float value;                /* 0x00 */
    float target;               /* 0x04 */
    float speed;                /* 0x08 */
    float accel;                /* 0x0C */
    float decel;                /* 0x10 */
    float maxSpeed;             /* 0x14 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x134];
    EasedValue push;            /* 0x134 */
} PLAYER;

extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);

void MAGNABOOTS_UpdatePushStrength__FP6PLAYER(PLAYER *player)
{
    GU_AccelDescel__FPffT0fff(&player->push.value, player->push.target, &player->push.speed,
        player->push.accel, player->push.decel, player->push.maxSpeed);
}
