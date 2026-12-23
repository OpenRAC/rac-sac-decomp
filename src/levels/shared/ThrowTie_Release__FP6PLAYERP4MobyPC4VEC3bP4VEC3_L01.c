/* ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3 -- 2588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a tie from the player's hand. The first tie of a throw looks for targets and
 * releases one more tie for each of them, then fans out the ties that are left over.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct TetherParams {
    char pad_00[0xD];
    unsigned char takesAllTies;             /* 0x0D */
} TetherParams;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    TetherParams *params;                   /* 0x54 */
    struct ThrowTieContent *state;          /* 0x58 */
    char pad_5C[0x14];
    int target;                             /* 0x70 */
} Moby;

typedef struct ThrowTieContent {
    int unk_000;
    char trail[0x1C];                       /* 0x004 */
    char burst[0xEC];                       /* 0x020 */
    float unk_10C;
    VEC3 direction;                         /* 0x110 */
    char pad_11C[0xC];
    VEC3 unk_128;
    VEC3 up;                                /* 0x134 */
    VEC3 unk_140;
    VEC3 start;                             /* 0x14C */
    Moby *target;                           /* 0x158 */
    int hits[5];                            /* 0x15C */
    int hitCount;                           /* 0x170 */
    char pad_174[0x50];
    int unk_1C4;
    float level;                            /* 0x1C8 */
    char pad_1CC[0xD];
    unsigned char unk_1D9;
    unsigned char unk_1DA;
    unsigned char unk_1DB;
    unsigned char unk_1DC;
    unsigned char unk_1DD;
    unsigned char unk_1DE;
    unsigned char firstPerson;              /* 0x1DF */
    unsigned char trailType;                /* 0x1E0 */
} ThrowTieContent;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;                     /* 0x5C */
    unsigned int ammo;                      /* 0x60 */
} GadgetData;

typedef struct ThrowTieLevel {
    unsigned char unk_00;
    unsigned int tieCount;                  /* 0x04 */
    unsigned char unk_08;
} ThrowTieLevel;

typedef struct AutoAimConfig AutoAimConfig;
typedef struct RibbonSettings RibbonSettings;

extern const ThrowTieLevel D_L01_002AE4A8[];
extern unsigned char D_L01_0026CB25;
extern int D_L01_0026CB28;
extern int D_L01_0026CB2C;
extern const AutoAimConfig D_L01_002AE3B0;
extern const RibbonSettings D_L01_002AE3D0;
extern const RibbonSettings D_L01_002AE3F8;
extern const RibbonSettings D_L01_002AE420;
extern const RibbonSettings D_L01_002AE448;
extern const RibbonSettings D_L01_002AE470;
extern struct { PLAYER *player; } g_pActivePlayer;
extern const VEC3 g_zeroVec3;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern unsigned int ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(
    Moby **list, unsigned int max, const VEC3 *pos, float range, int highPriority);
extern int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
    PLAYER *player, int max, Moby **list, VEC3 *direction, const MATRIX4 *aim, const VEC3 *pos,
    float range, int firstPerson, const AutoAimConfig *config);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, unsigned char mode);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void ThrowTie_SetIdealReleaseDir__FP4Mobyb(Moby *moby, int firstPerson);
extern void ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(
    ThrowTieContent *content, int blade, int show);
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    void *group, int capacity, const RibbonSettings *settings);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int Smaller(unsigned int a, unsigned int b)
{
    return *Min(&a, &b);
}

static __inline__ void LimitTo(unsigned int *value, unsigned int max)
{
    if (*value > max) {
        *value = max;
    }
}

static __inline__ float Lerp(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

static __inline__ VEC3 *RotateY(VEC3 *out, const VEC3 *v, float angle)
{
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(out, v, angle);
    return out;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(VEC3 *v, const float *scale)
{
    v->x *= *scale;
    v->y *= *scale;
    v->z *= *scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(square);

        Scale(v, &scale);
    }
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

extern void ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(PLAYER *player, Moby *moby,
    const VEC3 *start, int isExtra, VEC3 *direction);

static __inline__ Moby *CreateTie(const Moby *moby)
{
    return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x422D8F0B, 0x422D8F0B, (const MATRIX4 *)moby,
        moby->mode);
}

/* Picks a direction between the two ends of the fan, t running from 0 to 1. */
static __inline__ VEC3 *FanDirection(VEC3 *out, const VEC3 *forward, float t)
{
    float from = -1.0f;
    float to = 1.0f;

    return RotateY(out, forward, Lerp(&from, &to, t));
}

/* Fans the given number of untargeted ties out in front of the player. */
static __inline__ void SpreadTies(PLAYER *player, Moby *moby, const MATRIX4 *aim,
    unsigned int left)
{
    float step = 1.0f / (float)left;
    unsigned int k;

    for (k = 0; k < left; k++) {
        VEC3 fanned;
        Moby *tie = CreateTie(moby);

        if (tie != 0) {
            tie->state->target = 0;
            ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(player, tie, &moby->pos, 1,
                FanDirection(&fanned, (const VEC3 *)&aim->forward, (float)k * step));
        } else {
            break;
        }
    }
}

/* Releases one tie for every target, then spreads the remaining ones. */
static __inline__ void ReleaseExtraTies(PLAYER *player, Moby *moby, ThrowTieContent *content,
    const MATRIX4 *aim, const ThrowTieLevel *level, GadgetData *gadget)
{
    Moby *targets[16];
    unsigned int extraTies = level->tieCount - 1;
    unsigned int found = 0;
    unsigned int count;
    unsigned int used;
    unsigned int i;

    LimitTo(&extraTies, gadget->ammo - 1);
    if (D_L01_0026CB25) {
        found = ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(targets, 16,
            (const VEC3 *)&aim->pos, 400.0f, 1);
        if (found != 0 && targets[0]->params->takesAllTies) {
            unsigned int j;

            for (j = 1; j < 16; j++) {
                targets[j] = targets[0];
            }
            found = 16;
            extraTies = 0;
        }
    }
    count = found;
    if (count < 16) {
        count += PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
            player, 16 - count, &targets[count], (VEC3 *)&aim->forward, aim, &moby->pos, 15.0f,
            FIRSTPERSON_IsActive__FP6PLAYER(player), &D_L01_002AE3B0);
        if (count < 16) {
            unsigned int more = 0;

            if (D_L01_0026CB25) {
                more = ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(&targets[count],
                    16 - count, (const VEC3 *)&aim->pos, 400.0f, 0);
            }
            count += more;
        }
    }
    LimitTo(&count, extraTies + 1);
    if (count != 0) {
        content->target = targets[0];
    }
    for (i = 1; i < count; i++) {
        Moby *tie = CreateTie(moby);

        if (tie != 0) {
            tie->state->target = targets[i];
            ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(player, tie, &moby->pos, 1, 0);
        } else {
            break;
        }
    }
    used = count != 0 ? count - 1 : 0;
    if (used < extraTies) {
        SpreadTies(player, moby, aim, extraTies - used);
    }
    gadget->ammo--;
    gadget->ammo -= extraTies;
}

static __inline__ void TiltForward(Moby *moby, const MATRIX4 *aim)
{
    VEC4 tilted;

    Copy4(&tilted, &aim->up);
    Add((VEC3 *)&tilted, (const VEC3 *)&aim->right);
    Normalize((VEC3 *)&tilted);
    Copy4(&moby->forward, &tilted);
}

void ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(PLAYER *player, Moby *moby,
    const VEC3 *start, int isExtra, VEC3 *direction)
{
    const ThrowTieLevel *level;
    GadgetData *gadget;
    ThrowTieContent *content = moby->state;
    const MATRIX4 *aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
    unsigned int i;

    content->level = GADGET_GetData__FUi(11)->level;
    level = &D_L01_002AE4A8[Smaller(content->level, 3)];
    gadget = GADGET_GetData__FUi(11);

    if (!isExtra) {
        ReleaseExtraTies(player, moby, content, aim, level, gadget);
    }

    moby->target = 0;
    moby->mode = 2;
    Copy(&moby->pos, &g_pActivePlayer.player->pos);
    moby->pos.y += 0.5f;
    content->unk_10C = 0.15f;
    content->unk_1D9 = 0;
    content->unk_1DB = 0;
    content->unk_1DC = level->unk_08;
    content->unk_1DD = 0;
    content->unk_1C4 = 0;
    content->unk_1DE = 0;
    for (i = 0; i < 5; i++) {
        content->hits[i] = 0;
    }
    content->hitCount = 0;
    content->firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer.player);

    if (direction != 0) {
        Copy(&content->direction, direction);
    } else if (content->firstPerson) {
        Copy(&content->direction, (const VEC3 *)&aim->forward);
    } else {
        AddScaled(&content->direction, (const VEC3 *)&aim->forward, (const VEC3 *)&aim->right, -0.5f);
        Normalize(&content->direction);
    }
    Copy(&content->unk_128, &g_zeroVec3);
    ThrowTie_SetIdealReleaseDir__FP4Mobyb(moby, content->firstPerson != 0);
    content->unk_1DA = level->unk_00;
    TiltForward(moby, aim);
    Cross((VEC3 *)&moby->right, &G_UpVector, (const VEC3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((VEC3 *)&moby->right);
    Cross((VEC3 *)&moby->up, (const VEC3 *)&moby->forward, (const VEC3 *)&moby->right);
    moby->up.w = 0.0f;
    Copy(&content->unk_140, &g_zeroVec3);
    Copy(&content->up, (const VEC3 *)&aim->up);
    ThrowTie_ShowBlade__FP15ThrowTieContent14ThrowTieBladesb(content, 0, 1);

    switch (content->trailType) {
    case 0:
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->trail, D_L01_0026CB28, &D_L01_002AE3D0);
        break;
    case 1:
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->trail, D_L01_0026CB28, &D_L01_002AE3F8);
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->burst, D_L01_0026CB2C, &D_L01_002AE420);
        break;
    case 2:
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->trail, D_L01_0026CB2C, &D_L01_002AE3F8);
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->burst, D_L01_0026CB2C, &D_L01_002AE420);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->trail, D_L01_0026CB2C, &D_L01_002AE448);
        RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
            content->burst, D_L01_0026CB2C, &D_L01_002AE470);
        break;
    }

    if (start != 0) {
        Copy(&content->start, start);
    } else {
        Copy(&content->start, &player->pos);
    }
}
