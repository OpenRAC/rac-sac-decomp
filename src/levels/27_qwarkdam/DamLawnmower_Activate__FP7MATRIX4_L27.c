/* DamLawnmower_Activate__FP7MATRIX4 -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the waiting lawnmower at the given matrix and hands the player and the
 * controller over to it.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    struct MobyType *type;         /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float speed;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct LawnmowerState {
    char pad_00[0x30];
    float speed;                    /* 0x30 */
} LawnmowerState;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct PlayerHolder {
    PLAYER *player;                 /* 0x00 */
} PlayerHolder;

extern Moby *D_L27_0020B744;        /* the lawnmower */
extern unsigned char D_L27_002AECA8;
extern PlayerHolder g_pActivePlayer;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop,
                                              int restart, float start);
extern void GCP_StartCodeControlled__FP6PLAYER(PLAYER *player);
extern void GCP_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void CAMDRIVER_Reset__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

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

void DamLawnmower_Activate__FP7MATRIX4(MATRIX4 *matrix)
{
    Moby *mower = D_L27_0020B744;

    if (mower != 0 && mower->mode == 0) {
        LawnmowerState *state = mower->state;

        CopyMatrix(&mower->matrix, matrix);
        mower->mode = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(mower, 1, 0.125f, 0, 1, 0.0f);
        GCP_StartCodeControlled__FP6PLAYER(g_pActivePlayer.player);
        GCP_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, &mower->matrix);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_pActivePlayer.player->moby, 30, 0.125f, 0, 1, 0.0f);
        CAMDRIVER_Reset__Fv();
        CONTROLLER_SetActiveContext__FUi(2);
        state->speed = 0.0f;
        mower->speed = 0.0f;
        mower->flags &= ~0x20;
        mower->flags &= ~0x10;
        g_pActivePlayer.player->moby->drawFlags |= 2;
        if (!GLOBAL_GetFlagBit__FUiUc(31, 1))
            D_L27_002AECA8 = 0;
    }
}
