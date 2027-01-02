/* UpdateBombs__10BombAttack -- 4036 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the field of bombs of the boss's bomb attack. The bombs are linked three by three:
 * each triangle whose last bomb exists gets its three edge lines and a looping sound when it is
 * new, then a glowing and an electric mesh fan of 21 vertices whose opacity follows the charge
 * of the bomb. While the last bomb detonates, the triangle damages Clank and the crates that
 * stand inside it. The texture scrolls of the two meshes advance at the end.
 *
 * The number of meshes that fit in the vertex buffer is computed and never used; of that division
 * the retail code keeps only the test of the divisor for zero. The partial sums of the centre and
 * the edge vectors of the three midpoints are stored and then overwritten before anything reads
 * them, as in the retail code.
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

typedef struct Moby Moby;
typedef int (*HitFn)(float force, Moby *self, int kind, int count, const VEC3 *pos, const VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;             /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x260 - 0x3C];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Line_Params {
    char pad_00[0x18];
} Line_Params;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct BombAttackData {
    Moby **links[30];               /* 0x0000 */
    Line_Group lines[30];           /* 0x0078 */
    Line_Group glowLines[30];       /* 0x0BB8 */
    VEC3 from[30];                  /* 0x16F8 */
    VEC3 to[30];                    /* 0x1860 */
    int lineCount;                  /* 0x19C8 */
    int linkCount;                  /* 0x19CC */
    float glowScroll;               /* 0x19D0 */
    float staticScroll;             /* 0x19D4 */
    Moby *bombs[21];                /* 0x19D8 */
    Moby *nearestBomb;              /* 0x1A2C */
    unsigned int sounds[10];        /* 0x1A30 */
    int nearestIndex;               /* 0x1A58 */
    int timer;                      /* 0x1A5C */
    int bombCount;                  /* 0x1A60 */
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

typedef struct BombVertex {
    float u;                        /* 0x00 */
    float v;                        /* 0x04 */
    unsigned int color;             /* 0x08 */
    float x;                        /* 0x0C */
    float y;                        /* 0x10 */
    float z;                        /* 0x14 */
} BombVertex;

extern PLAYER *g_pActivePlayer;

/* line type of the edges */
extern int D_L30_0025DE84;

/* line type of the glow around the edges */
extern int D_L30_0025DE88;

extern Line_Params D_L30_002995F0;
extern Line_Params D_L30_00299608;

/* triangle sound */
extern SOUND_ASSET_HANDLE D_L30_0039E4E8;

/* detonation sound */
extern SOUND_ASSET_HANDLE D_L30_0039E4F0;

extern unsigned int g_BombAttackMat;
extern unsigned int g_BombStaticMat;
extern BombVertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int unused);
extern int NefariousBomb_IsDetonating__FP4Moby(Moby *moby);
extern float NefariousBomb_GetChargePercent__FP4Moby(Moby *moby);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *line, int type, const VEC3 *from, const VEC3 *to, const Line_Params *params);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern unsigned char Nefarious_IsPosInsideTriangle__FP4MobyPC4VEC3T0N20(Moby *self, const VEC3 *pos, Moby *cornerA, Moby *cornerB, Moby *cornerC);
extern void FinalBossFightController_DamageClankVOUpdate__Fv(void);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int enemy, unsigned int attack, VEC3 *pos, VEC3 *dir, Moby *source);
extern Moby **FinalBossFightController_GetCrateList__Fv(void);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Midpoint(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Sub(out, b, a);
    AddScaled(out, a, out, 0.5f);
}

#define PUT_VERTEX(vertex, tu, tv, tint, corner)                            \
    {                                                                       \
        BombVertex *out;                                                    \
        do {                                                                \
            out = (vertex);                                                 \
            out->u = (tu);                                                  \
            out->v = (tv);                                                  \
            out->color = (tint);                                            \
        } while (0);                                                        \
        out->x = (corner)->x;                                               \
        out->y = (corner)->y;                                               \
        out->z = (corner)->z;                                               \
    }

/* A fan of seven triangles around the centre; the last one is empty. */
#define PUT_FAN(vertex, scroll, size, half, third, color)                   \
    do {                                                                    \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, scroll, scroll, color, a);                     \
        PUT_VERTEX(vertex++, half, scroll, color, &ab);                     \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, half, scroll, color, &ab);                     \
        PUT_VERTEX(vertex++, size, scroll, color, b);                       \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, size, scroll, color, b);                       \
        PUT_VERTEX(vertex++, half, half, color, &bc);                       \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, half, half, color, &bc);                       \
        PUT_VERTEX(vertex++, scroll, size, color, c);                       \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, scroll, size, color, c);                       \
        PUT_VERTEX(vertex++, scroll, half, color, &ca);                     \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, scroll, half, color, &ca);                     \
        PUT_VERTEX(vertex++, scroll, scroll, color, a);                     \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
        PUT_VERTEX(vertex++, third, third, color, &centre);                 \
    } while (0)

/* Starts the line of an edge and the glow around it. */
static __inline__ void StartEdge(BombAttackData *data, int edge)
{
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&data->lines[edge], D_L30_0025DE84, &data->from[edge], &data->to[edge], &D_L30_002995F0);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&data->glowLines[edge], D_L30_0025DE88, &data->from[edge], &data->to[edge], &D_L30_00299608);
}

void UpdateBombs__10BombAttack(BombAttack *self)
{
    Moby *moby = self->context->moby;
    BombAttackData *data = self->context->data;
    int flash = 0;
    int i;
    BombVertex *vertex = DRAW_GetVertexBuffer__Fv();
    unsigned int room = DRAW_GetVertexBufferSpace__Fv() / (21 * sizeof(BombVertex));

    if (data->bombCount == 21)
        flash = data->timer >= 36;

    for (i = 0; i < data->linkCount; i += 3) {
        if (*data->links[i + 2] != 0) {
            int detonating = NefariousBomb_IsDetonating__FP4Moby(*data->links[i + 2]);
            const VEC3 *a = &(*data->links[i])->pos;
            const VEC3 *b = &(*data->links[i + 1])->pos;
            const VEC3 *c = &(*data->links[i + 2])->pos;
            VEC3 centre;
            VEC3 ab;
            VEC3 bc;
            VEC3 ca;

            Copy(&data->from[i], a);
            Copy(&data->to[i], b);
            Copy(&data->from[i + 1], b);
            Copy(&data->to[i + 1], c);
            Copy(&data->from[i + 2], c);
            Copy(&data->to[i + 2], a);

            if (i >= data->lineCount) {
                StartEdge(data, i);
                StartEdge(data, i + 1);
                StartEdge(data, i + 2);
                data->lineCount += 3;
                data->sounds[i / 3] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L30_0039E4E8, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }

            Copy(&centre, a);
            Add(&centre, &centre, b);
            Add(&centre, &centre, c);
            Scale(&centre, &centre, 0.33333f);
            SOUND_SetPosition__FUiPC4VEC3(data->sounds[i / 3], &centre);
            if (flash)
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L30_0039E4F0, &centre, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);

            Midpoint(&ab, a, b);
            Midpoint(&bc, b, c);
            Midpoint(&ca, c, a);

            {
                unsigned int color = ((unsigned int)(NefariousBomb_GetChargePercent__FP4Moby(*data->links[i + 2]) * 255.0f) << 24) | 0xFF3333;
                float scroll = data->glowScroll;
                float size = scroll + 5.0f;
                float half = scroll + 2.5f;
                float third = scroll + 1.66665f;

                PUT_FAN(vertex, scroll, size, half, third, color);
                DRAW_PushMesh__FiUii(21, g_BombAttackMat, 21);
                vertex = DRAW_GetVertexBuffer__Fv();
            }

            {
                unsigned int color = ((unsigned int)(NefariousBomb_GetChargePercent__FP4Moby(*data->links[i + 2]) * 200.0f) << 24) | 0xFFFFFF;
                float scroll = data->staticScroll;
                float size = scroll + 10.0f;
                float half = scroll + 5.0f;
                float third = scroll + 3.3333f;

                PUT_FAN(vertex, scroll, size, half, third, color);
                DRAW_PushMesh__FiUii(21, g_BombStaticMat, 21);
                vertex = DRAW_GetVertexBuffer__Fv();
            }

            if (detonating) {
                Moby **crates;
                int j;

                if (Nefarious_IsPosInsideTriangle__FP4MobyPC4VEC3T0N20(moby, &g_pActivePlayer->pos, *data->links[i], *data->links[i + 1], *data->links[i + 2])) {
                    FinalBossFightController_DamageClankVOUpdate__Fv();
                    ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer->moby, 0x985C7186, 0x7BCDA250, 0, &moby->pos, moby);
                }
                crates = FinalBossFightController_GetCrateList__Fv();
                for (j = 0; j < 4; j++) {
                    Moby *crate = crates[j];

                    if ((crate->flags & 7) == 1 &&
                        Nefarious_IsPosInsideTriangle__FP4MobyPC4VEC3T0N20(moby, &crate->pos, *data->links[i], *data->links[i + 1], *data->links[i + 2]))
                        crate->type->hit(1.0f, crate, 17, 1, &moby->pos, &moby->forward, moby);
                }
            }
        }
    }

    data->staticScroll += 0.75f;
    data->glowScroll += 0.1f;
    if (data->staticScroll >= 32768.0f)
        data->staticScroll -= 32768.0f;
}
