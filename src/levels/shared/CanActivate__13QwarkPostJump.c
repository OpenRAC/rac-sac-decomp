/* CanActivate__13QwarkPostJump -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The post jump state can start once the ground is within reach; the
 * player is then put on the height that was found. The water
 * height and the fall status that the check also reports are not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef enum PLR_FALL_STATUS {
    PLR_FALL_STATUS_NONE
} PLR_FALL_STATUS;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct QwarkPostJump {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} QwarkPostJump;

extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    PLAYER *player, float *groundY, float above, float below, float *waterY,
    PLR_FALL_STATUS *status, VEC3 *normal);

int CanActivate__13QwarkPostJump(QwarkPostJump *self)
{
    PLAYER *player = self->machine->player;
    float groundY = 0.0f;
    float waterY = 0.0f;
    PLR_FALL_STATUS status;

    if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
            player, &groundY, 0.1f, 0.7f, &waterY, &status, 0) != 0) {
        return 0;
    }
    player->pos.y = groundY;
    return 1;
}
