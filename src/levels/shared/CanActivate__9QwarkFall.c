/* CanActivate__9QwarkFall -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Qwark has no ground below him: if so his fall speed starts at zero,
 * otherwise his height eases toward the ground that was found.
 * The fall status written by the ground check is not read.
 */

typedef int PLR_FALL_STATUS;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct QWARK {
    char pad_000[0xB0];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0x124];
    float heightTarget;                     /* 0x1D8 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkFall {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkFall;

extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(QWARK *player, float *height,
    float up, float down, float *distance, PLR_FALL_STATUS *status, VEC3 *normal);

int CanActivate__9QwarkFall(QwarkFall *self)
{
    float height;
    PLR_FALL_STATUS status;
    QWARK *player = self->states->player;

    if (!PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(player, &height, 0.5f, 1.0f, 0,
            &status, 0)) {
        player->heightTarget = height;
        return 0;
    }
    player->fallSpeed = 0.0f;
    return 1;
}
