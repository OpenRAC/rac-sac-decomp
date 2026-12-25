/* PostAnimCallback__8DisguiseP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the prop of the disguise to the bone it hangs on, or to the position of
 * the player's moby when it has none.
 */

typedef struct SkelAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} SkelAnim;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    SkelAnim *anim;                 /* 0x48 */
} Moby;

typedef struct ClankDisguiseParams {
    unsigned int anim;              /* 0x00 */
    char pad_04[8];
    int bone;                       /* 0x0C, -1 for none */
    float animSpeed;                /* 0x10 */
} ClankDisguiseParams;

typedef struct DisguiseData {
    Moby *moby;                     /* 0x00 */
    int substate;                   /* 0x04 */
    const ClankDisguiseParams *params;      /* 0x08 */
    unsigned int savedContext;      /* 0x0C */
} DisguiseData;

typedef struct PLAYER PLAYER;

typedef struct PlayerStates {
    char pad_00[0xC];
    DisguiseData *data;             /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} PlayerStates;

typedef struct Disguise {
    int unk_00;
    PlayerStates *machine;          /* 0x04 */
    char pad_08[0xC];
} Disguise;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__8DisguiseP4Moby(Disguise *self, Moby *moby)
{
    DisguiseData *data = self->machine->data;

    if (data->moby != 0) {
        if (data->params->bone != -1) {
            VEC3 pos;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, data->params->bone, 1, 0);
            Copy(&data->moby->pos, &pos);
        } else {
            Copy(&data->moby->pos, &moby->pos);
        }
    }
}
