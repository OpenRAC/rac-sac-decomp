/* UberDoor_CheckPlayerActivate__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the door reacts to the player and the player is close enough.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct UberDoorParams {
    char pad_00[0x2C];
    unsigned char playerActivates;  /* 0x2C */
} UberDoorParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x18];
    UberDoorParams *params;         /* 0x54 */
} Moby;

extern Moby *g_pActivePlayer;
extern int UberDoor_CheckActivatePos__FP4MobyPC4VEC3(Moby *self, const VEC3 *position);

int UberDoor_CheckPlayerActivate__FP4Moby(Moby *self)
{
    UberDoorParams *params = self->params;

    if (params->playerActivates
        && UberDoor_CheckActivatePos__FP4MobyPC4VEC3(self, &g_pActivePlayer->position))
        return 1;
    return 0;
}
