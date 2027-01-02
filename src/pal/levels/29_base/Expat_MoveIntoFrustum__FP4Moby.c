/* Expat_MoveIntoFrustum__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sends an expat that has been off the screen for a while to a position from
 * which it can fire. Returns 1 when it was sent.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate Navigate;

typedef struct ExpatData {
    char pad_00[0x78];
    float unk_78;                            /* 0x78 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    Navigate *params;                       /* 0x54 */
    ExpatData *state;                       /* 0x58 */
    char pad_5C[0x14];
    float offScreenTimer;                   /* 0x70 */
} Moby;

extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern void GU_GetFirePos__FP4VEC2PC4VEC3ff(VEC2 *out, const VEC3 *pos, float marginX, float marginZ);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const void *pos, int now);

int Expat_MoveIntoFrustum__FP4Moby(Moby *moby)
{
    Navigate *navigate = moby->params;
    ExpatData *data = moby->state;
    VEC2 firePos;
    VEC4 target;

    if (GU_IsOnScreen__FPC4VEC3(&moby->pos)) {
        moby->offScreenTimer = 2.0f;
        return 0;
    }
    if (moby->offScreenTimer >= 0.0f) {
        moby->offScreenTimer -= 1.0f / 25.0f;
        return 0;
    }
    if (data->unk_78 != 0.0f) {
        GU_GetFirePos__FP4VEC2PC4VEC3ff(&firePos, &moby->pos, 3.0f, 4.5f);
    } else {
        GU_GetFirePos__FP4VEC2PC4VEC3ff(&firePos, &moby->pos, 5.0f, 8.25f);
    }
    target.x = firePos.x;
    target.z = firePos.y;
    target.y = moby->pos.y;
    target.w = 1.0f;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target, 1);
    return 1;
}
