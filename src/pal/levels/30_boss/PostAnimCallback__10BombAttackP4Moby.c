/* PostAnimCallback__10BombAttackP4Moby -- 868 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the bomb attack after animating: throws one bomb in the first throw and two
 * in each later one, waits between series for a time set by the difficulty, and
 * returns to animation 0 once all bombs are out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct AnimSub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimSub;

typedef struct SuitState {
    char pad_00[0x58];
    int anim;                       /* 0x58 */
} SuitState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[8];
    AnimSub *sub;                   /* 0x48 */
    char pad_4C[0xC];
    SuitState *state;               /* 0x58 */
} Moby;

typedef struct BombAttackData {
    Moby **links[30];               /* 0x0000 */
    char pad_0078[0x19CC - 0x78];
    int linkCount;                  /* 0x19CC */
    char pad_19D0[8];
    Moby *bombs[21];                /* 0x19D8 */
    Moby *nearestBomb;              /* 0x1A2C */
    char pad_1A30[0x1A58 - 0x1A30];
    int nearestIndex;               /* 0x1A58 */
    int timer;                      /* 0x1A5C */
    int bombCount;                  /* 0x1A60 */
    unsigned char throwing;         /* 0x1A64 */
    unsigned char thrown;           /* 0x1A65 */
} BombAttackData;

typedef struct StateContext {
    char pad_00[0xC];
    BombAttackData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BombAttack {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BombAttack;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern int LEVEL_GetDifficulty__Fv(void);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char group);
extern void UpdateBombs__10BombAttack(BombAttack *self);
extern int NefariousBomb_IsDetonating__FP4Moby(Moby *moby);
extern void CalculateTargetBombPosition__10BombAttackP4VEC3(BombAttack *self, VEC3 *out);
extern void NefariousBomb_Fire__FP4MobyP4VEC3T1(Moby *moby, VEC3 *start, VEC3 *end);

static __inline__ void SetRow(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void SetMatrix(MATRIX4 *out, float zx, float zy, float zz, float zw, float xx, float xy, float xz, float xw,
    float yx, float yy, float yz, float yw, float px, float py, float pz, float pw)
{
    SetRow(&out->row[2], zx, zy, zz, zw);
    SetRow(&out->row[0], xx, xy, xz, xw);
    SetRow(&out->row[1], yx, yy, yz, yw);
    SetRow(&out->row[3], px, py, pz, pw);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    SetMatrix(out, in->row[2].x, in->row[2].y, in->row[2].z, in->row[2].w,
        in->row[0].x, in->row[0].y, in->row[0].z, in->row[0].w,
        in->row[1].x, in->row[1].y, in->row[1].z, in->row[1].w,
        in->row[3].x, in->row[3].y, in->row[3].z, in->row[3].w);
}

static __inline__ void SetPosition(MATRIX4 *matrix, const VEC3 *pos)
{
    matrix->row[3].x = pos->x;
    matrix->row[3].y = pos->y;
    matrix->row[3].z = pos->z;
}

static __inline__ void PlayAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
}

static __inline__ int BombsInThrow(const BombAttackData *data)
{
    return data->bombCount == 0 ? 1 : 2;
}

void PostAnimCallback__10BombAttackP4Moby(BombAttack *self, Moby *moby)
{
    BombAttackData *data = self->context->data;
    SuitState *state;
    unsigned int interval;

    UpdateBombs__10BombAttack(self);
    state = moby->state;
    if (data->bombCount == 21) {
        if (state->anim == 2 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            PlayAnim(moby, 0);
        if (NefariousBomb_IsDetonating__FP4Moby(data->bombs[20]))
            data->timer++;
        return;
    }

    interval = (unsigned int)(LEVEL_GetDifficulty__Fv() * 0.5f + 2.0f);
    if (data->throwing) {
        if (!data->thrown && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.5f) {
            VEC3 hand;
            MATRIX4 matrix;
            int count;
            int i;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &hand, 22, 1, 0);
            CopyMatrix(&matrix, &moby->matrix);
            SetPosition(&matrix, &hand);
            count = BombsInThrow(data);
            for (i = 0; i < count; i++) {
                VEC3 target;

                data->bombs[data->bombCount] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC341760D, 0xC341760D, &matrix, 0);
                CalculateTargetBombPosition__10BombAttackP4VEC3(self, &target);
                NefariousBomb_Fire__FP4MobyP4VEC3T1(data->bombs[data->bombCount], (VEC3 *)&matrix.row[3], &target);
                data->bombCount++;
            }
            data->thrown = 1;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->thrown = 0;
            if (data->bombCount < 3) {
                PlayAnim(moby, 2);
                moby->sub->speed = 1.5f;
            } else {
                data->throwing = 0;
                PlayAnim(moby, 0);
                data->timer = 1;
            }
        }
    } else if (data->timer % interval == 0) {
        PlayAnim(self->context->moby, 2);
        moby->sub->speed = 1.5f;
        data->throwing = 1;
    }
    data->timer++;
}
