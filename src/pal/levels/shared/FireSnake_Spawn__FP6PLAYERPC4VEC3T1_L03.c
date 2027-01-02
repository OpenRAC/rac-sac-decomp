/* FireSnake_Spawn__FP6PLAYERPC4VEC3T1 -- 852 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates the fire snake of a player at a position: lays its points out along the
 * direction, starts its line and oscillators and plays its sound. When no moby is free, the
 * first snake of the list is destroyed to make room.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    struct FireSnakeData *data;             /* 0x58 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
} MobyType;

typedef struct FireSnakeOscillator {
    char unk_00[0x20];
} FireSnakeOscillator;

typedef struct FireSnakeData {
    PLAYER *owner;                          /* 0x000 */
    VEC3 points[10];                        /* 0x004 */
    VEC3 offsets[10];                       /* 0x07C */
    VEC3 direction;                         /* 0x0F4 */
    VEC3 startPos;                          /* 0x100 */
    char lines[0x60];                       /* 0x10C */
    FireSnakeOscillator oscillators[10];    /* 0x16C */
    VEC2 heading;                           /* 0x2AC */
    float waveSpeed;                        /* 0x2B4 */
    float wavePhase;                        /* 0x2B8 */
    float waveSize;                         /* 0x2BC */
    float time;                             /* 0x2C0 */
    int sound;                              /* 0x2C4 */
    unsigned char transformed;              /* 0x2C8 */
} FireSnakeData;

extern MobyType *D_L03_00295A84;
extern int D_L03_00295A80;
extern char D_L03_002D6FF0[];
extern const VEC3 G_AtVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const void *matrix, unsigned int flags, void *data);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int now);
extern unsigned int PlasmaWhipShared_GetLineColor__Fv(void);
extern void BendyLine_Start__FP10Line_GroupiPC4VEC3iPC15BendyLineParamsUi(void *lines, int system, const VEC3 *points, int count, const void *params, unsigned int color);
extern void FireSnakeOscillator_Reset__FP19FireSnakeOscillator(FireSnakeOscillator *oscillator);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern const SOUND_ASSET_HANDLE *PlasmaWhip_Get__F15PlasmaWhipSound(int sound);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char priority, int unk);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *in, float scale)
{
    SetVec3(out, in->x * scale, in->y * scale, in->z * scale);
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* The way from one position to another, on the ground. */
static __inline__ void GroundOffset(VEC2 *out, const VEC3 *to, const VEC3 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

static __inline__ void NormalizeVec2(VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.53674316e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

Moby *FireSnake_Spawn__FP6PLAYERPC4VEC3T1(PLAYER *player, const VEC3 *pos, const VEC3 *direction)
{
    VEC3 step;
    FireSnakeData *data;
    int sound;
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L03_00295A84, 0xF6978A97, 0, 0xFF, 0);

    if (moby == 0) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(D_L03_00295A84->mobys, 1);
        moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L03_00295A84, 0xF6978A97, 0, 0xFF, 0);
    }
    moby->mode = 0;
    ScaleVec3(&step, direction, 0.01f);
    data = moby->data;
    data->owner = player;
    CopyVec3(&data->points[0], pos);
    SetVec3(&data->offsets[0], 0.0f, 0.0f, 0.0f);
    CopyVec3(&data->direction, &G_AtVector);
    {
        int i;

        for (i = 1; i < 10; i++) {
            AddVec3(&data->points[i], &data->points[i - 1], &step);
            SetVec3(&data->offsets[i], 0.0f, 0.0f, 0.0f);
        }
    }
    CopyVec3(&data->startPos, &player->pos);
    BendyLine_Start__FP10Line_GroupiPC4VEC3iPC15BendyLineParamsUi(data->lines, D_L03_00295A80, data->points, 10, D_L03_002D6FF0, PlasmaWhipShared_GetLineColor__Fv());
    GroundOffset(&data->heading, pos, &player->pos);
    NormalizeVec2(&data->heading);
    data->waveSpeed = 6.2831855f * (1.0f / 25.0f);
    data->wavePhase = 0.0f;
    data->waveSize = 2.0f;
    data->time = 0.0f;
    {
        int i;

        for (i = 0; i < 10; i++)
            FireSnakeOscillator_Reset__FP19FireSnakeOscillator(&data->oscillators[i]);
    }
    sound = (data->transformed = GADGET_IsTransformed__FUi(7)) ? 7 : 6;
    CopyVec3(&moby->pos, pos);
    data->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, PlasmaWhip_Get__F15PlasmaWhipSound(sound), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    return moby;
}
