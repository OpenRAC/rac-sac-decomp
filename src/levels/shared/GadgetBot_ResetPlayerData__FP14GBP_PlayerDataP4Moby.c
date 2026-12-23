/* GadgetBot_ResetPlayerData__FP14GBP_PlayerDataP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the data of the player-controlled gadget bot: both facings are taken from the
 * bot, the movement vectors are cleared and the spring is started at rest.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
} Moby;

typedef struct SPRING_F {
    float field_00[6];
} SPRING_F;

typedef struct GBP_PlayerData {
    VEC3 facing;                    /* 0x00 */
    VEC3 wantedFacing;              /* 0x0C */
    VEC3 velocity;                  /* 0x18 */
    float unk_24;
    float unk_28;
    float unk_2C;
    SPRING_F spring;                /* 0x30 */
    VEC3 unk_48;
    VEC3 unk_54;
    float unk_60;
    int unk_64;
    float cameraHeight;             /* 0x68 */
    int unk_6C;
    int unk_70;
    unsigned char unk_74;
} GBP_PlayerData;

extern VEC3 g_zeroVec3;
extern void GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(SPRING_F *spring, float a, float b, float c, float d);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void GadgetBot_ResetPlayerData__FP14GBP_PlayerDataP4Moby(GBP_PlayerData *data, Moby *bot)
{
    CopyVec3(&data->facing, &bot->forward);
    CopyVec3(&data->wantedFacing, &bot->forward);
    CopyVec3(&data->velocity, &g_zeroVec3);
    CopyVec3(&data->unk_48, &g_zeroVec3);
    CopyVec3(&data->unk_54, &g_zeroVec3);
    data->unk_24 = data->unk_28 = data->unk_2C = 0.0f;
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&data->spring, 0.0f, 0.1f, 0.2f, 100000.0f);
    data->unk_60 = 0.0f;
    data->cameraHeight = 0.25f;
    data->unk_64 = 1;
    data->unk_6C = 0;
    data->unk_70 = 0;
    data->unk_74 = 0;
}
