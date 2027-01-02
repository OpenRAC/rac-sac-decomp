/* KlunkGadgetbotAttack_Run__FP4Moby -- 628 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates four gadgetbots facing the four quarters, starts a round of fire every 75 frames
 * and, from frame 750 on, sets flag 8 on those that have neither flag 2 nor flag 4.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct AttackState {
    VEC3 velocity;                  /* 0x00 */
    struct Moby *bots[4];           /* 0x0C */
    int timer;                      /* 0x1C */
    int current;                    /* 0x20 */
} AttackState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    AttackState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

struct SOUND_ASSET_HANDLE;

extern const MATRIX4 g_identityMatrix;
extern const VEC3 D_L30_00298CA0[];
extern char G_kgaSoundHandle[];
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *m, int n);
extern void KlunkGadgetbot_Setup__FP4MobyPC4VEC3(Moby *self, const VEC3 *offset);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id,
                                                                    const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b,
    float distance, unsigned char c, int d);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int IsEvery(float timer, int period)
{
    return (int)timer % period == 0;
}

void KlunkGadgetbotAttack_Run__FP4Moby(Moby *self)
{
    AttackState *state = self->state;
    MATRIX4 matrix;
    VEC3 pos;

    CopyMatrix(&matrix, &g_identityMatrix);
    Copy(&pos, (const VEC3 *)&self->matrix.row[3]);
    if (self->timer == 0.0f) {
        int i;

        self->flags |= 0x20;
        for (i = 0; i < 4; i++) {
            Copy((VEC3 *)&matrix.row[3], &pos);
            state->bots[i] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFFE9696F, 0xBB7355DB, &matrix, 0);
            KlunkGadgetbot_Setup__FP4MobyPC4VEC3(state->bots[i], &D_L30_00298CA0[i]);
            VEC_rotateMatrix4AroundY__FP7MATRIX4f(&matrix, 1.57079637f);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(
                2, (const VEC3 *)&self->matrix.row[3]);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, (const struct SOUND_ASSET_HANDLE *)G_kgaSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0,
                0);
        }
    } else if (self->timer >= 750.0f) {
        int i;

        for (i = 0; i < 4; i++) {
            Moby *bot = state->bots[i];

            if (!(bot->flags & 6))
                bot->flags |= 8;
        }
    } else if (IsEvery(self->timer, 75)) {
        self->mode = 3;
        state->timer = 0;
        state->current = 0;
    }
    self->timer += 1.0f;
}
