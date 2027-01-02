/* ChangeSubstate__29HenchbotCarnival_ChargeAttackUi -- 608 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters a substate of the charge: starts its animation and prepares its
 * movement, a navigation point ahead for the run and a landing point for the
 * end. The height of the direction is copied and then cleared.
 */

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

typedef struct Navigate {
    char pad_00[8];
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    char pad_10[0xC];
    float unk_1C;                   /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
} Navigate;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[8];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct ChargeAttackData {
    unsigned char unk_00;           /* 0x00 */
    float progress;                 /* 0x04 */
    float rate;                     /* 0x08 */
    unsigned int substate;          /* 0x0C */
    VEC3 landing;                   /* 0x10 */
} ChargeAttackData;

typedef struct StateOwner {
    char pad_00[0xC];
    ChargeAttackData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateOwner;

typedef struct HenchbotCarnival_ChargeAttack {
    int unk_00;
    StateOwner *owner;              /* 0x04 */
} HenchbotCarnival_ChargeAttack;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4(Moby *self, VEC4 *pos);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

void ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(HenchbotCarnival_ChargeAttack *self,
                                                      unsigned int substate)
{
    Moby *moby = self->owner->moby;
    ChargeAttackData *data = self->owner->data;
    Navigate *navigate = moby->navigate;

    switch (substate) {
    case 0:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.2f, 0, 1, 0.0f);
        moby->anim->speed *= 2.0f;
        data->unk_00 = 0;
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.2f, 0, 1, 0.2f);
        break;
    case 2: {
        VEC4 target;
        VEC3 direction;

        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.2f, 0, 1, 0.0f);
        Copy(&direction, (VEC3 *)&moby->forward);
        direction.y = 0.0f;
        AddScaled((VEC3 *)&target, (VEC3 *)&moby->pos, &direction, 3.0f);
        HenchbotCarnival_SetNavPoint__FP4MobyP4VEC4(moby, &target);
        break;
    }
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.2f, 0, 1, 0.0f);
        navigate->unk_1C = 0.0f;
        navigate->unk_24 = 0.0f;
        navigate->unk_20 = 0.0f;
        navigate->unk_08 = 0.0f;
        navigate->unk_0C = 0.0f;
        break;
    case 4:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.2f, 0, 1, 0.0f);
        data->progress = 0.0f;
        data->rate = 1.0f / (MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 13) * 25.0f);
        AddScaled(&data->landing, (VEC3 *)&moby->pos, (VEC3 *)&moby->forward, 1.5f);
        break;
    }
    data->substate = substate;
}
