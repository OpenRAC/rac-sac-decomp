/* Begin__13EnemyTakeDown -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the take-down: puts the enemy in front of the player, facing the same way, and
 * starts its animation in step with the player's. The result of the flag change is not used.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct AnimTranslator {
    char pad_00[0x6C];
    int unk_6C;                 /* 0x6C, copied from the player */
    int unk_70;
    unsigned char ended;        /* 0x74 */
} AnimTranslator;

typedef struct BehaviorMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, int keep, int set);
} BehaviorMethod;

typedef struct BehaviorTable {
    char pad_00[0x10];
    BehaviorMethod changeFlags; /* 0x10 */
} BehaviorTable;

/* The part all enemies have at the start of their state. */
typedef struct Behavior {
    float health;               /* 0x00 */
    const BehaviorTable *table; /* 0x04 */
} Behavior;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;      /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    const MobyType *type;       /* 0x40 */
    char pad_44[0x14];
    Behavior *state;            /* 0x58 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x37C];
    int unk_3BC;                /* 0x3BC */
} PLAYER;

typedef struct Attachment {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} Attachment;

typedef struct AttachedMoby {
    char pad_00[0x58];
    Attachment *parts;          /* 0x58 */
} AttachedMoby;

typedef struct EnemyTakeDownConfig {
    unsigned int anim;          /* 0x00 */
    unsigned int endAnim;       /* 0x04 */
    float distance;             /* 0x08 */
    unsigned char restart;      /* 0x0C */
} EnemyTakeDownConfig;

typedef struct EnemyMachine {
    char pad_00[0xC];
    AnimTranslator *translator; /* 0x0C */
    Moby *moby;                 /* 0x10 */
} EnemyMachine;

typedef struct EnemyTakeDown {
    char pad_00[0x4];
    EnemyMachine *machine;      /* 0x04 */
    int unk_08;
    const EnemyTakeDownConfig *config;  /* 0x0C */
    const unsigned char *joint; /* 0x10 */
    AttachedMoby *attachment;   /* 0x14 */
} EnemyTakeDown;

extern PLAYER *g_pActivePlayer;
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void AnimTranslator_Init__FP14AnimTranslatori(AnimTranslator *translator, int joint);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);

static __inline__ Behavior *GetBehavior(Moby *moby)
{
    return (moby->type->info->flags & 0x4000) ? moby->state : 0;
}

static __inline__ void ChangeFlags(Behavior *behavior, int keep, int set)
{
    if (behavior != 0)
        behavior->table->changeFlags.call((char *)behavior + behavior->table->changeFlags.offset, keep, set);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ Attachment *GetPart(AttachedMoby *moby, int index)
{
    return &moby->parts[index];
}

void Begin__13EnemyTakeDown(EnemyTakeDown *self)
{
    PLAYER *player = g_pActivePlayer;
    EnemyMachine *machine = self->machine;
    Moby *moby = machine->moby;
    AnimTranslator *translator = machine->translator;

    CopyMatrix(&moby->matrix, &player->matrix);
    AddScaled(&moby->matrix.row[3], &moby->matrix.row[2], self->config->distance);
    MOBY_SnapMobyAnim__FP4MobyUif(moby, self->config->anim, 0.0f);
    translator->unk_6C = player->unk_3BC;
    translator->ended = 0;
    AnimTranslator_Init__FP14AnimTranslatori(translator, 5);
    AnimTranslator_Start__FP14AnimTranslatorb(translator, self->config->restart);
    if (self->attachment != 0)
        GetPart(self->attachment, *self->joint)->flags |= 0x10;
    ChangeFlags(GetBehavior(moby), -1, 0x8);
}
