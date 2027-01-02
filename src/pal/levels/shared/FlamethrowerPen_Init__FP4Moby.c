/* FlamethrowerPen_Init__FP4Moby -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the flame thrower pen in the hands of the player: constructs its
 * variables, sets the first person gun offsets and the nozzle's matrix,
 * clears the chain of joints, plays the draw sound and lets the help texts
 * show again when asked to.
 *
 * The two rows of values at 0xD4 are filled in one loop of four steps although
 * they lie only three values apart, so the first value of the second row is
 * written twice: one, then zero. The turns of the joints are also set twice:
 * by the construction and by the loop that clears the chain.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    struct Moby *moby;              /* 0x260 */
} PLAYER;

#define JOINT_COUNT 5

typedef struct PenVars {
    PLAYER *player;                 /* 0x00 */
    float cooldown;                 /* 0x04 */
    MATRIX4 nozzle;                 /* 0x08 */
    VEC3 joint[JOINT_COUNT];        /* 0x48 */
    QUAT turn[JOINT_COUNT];         /* 0x84 */
    float unk_D4[7];                /* 0xD4, the byte at 0xEC is also a flag */
    int scorchDelay;                /* 0xF0 */
    float flamePhase[JOINT_COUNT];  /* 0xF4 */
    float smokePhase[JOINT_COUNT];  /* 0x108 */
    float sparkPhase[JOINT_COUNT];  /* 0x11C */
    unsigned int sound;             /* 0x130 */
} PenVars;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[8];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    PenVars *vars;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct HelpEntry {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    int unk_08[2];
} HelpEntry;

extern struct { PLAYER *player; } g_pActivePlayer;
extern const VEC3 g_zeroVec3;
extern const VEC3 D_L01_002ABB88;
extern const QUAT D_L01_003AAD30;
extern HelpEntry D_L01_002ABBE0[3];
extern unsigned int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L01_003ACE30;
extern unsigned char D_L01_00254F90;

extern void FlamethrowerPen_PostAnimCallback__FP4Moby(Moby *moby);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *offset, const VEC3 *rotation, float f0, float f1, float f2, int flag);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

static __inline__ void ConstructTurn(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ PenVars *Construct(PenVars *vars)
{
    if (vars != 0) {
        QUAT *q = vars->turn;
        int i;

        for (i = JOINT_COUNT - 1; i != -1; i--) {
            ConstructTurn(q);
            q++;
        }
    }
    return vars;
}

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->fwd.x = s->fwd.x;
    d->fwd.y = s->fwd.y;
    d->fwd.z = s->fwd.z;
    d->fwd.w = s->fwd.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static __inline__ void SetPairs(float *a, float *b)
{
    int i;

    for (i = 0; i < 4; i++) {
        a[i] = 0.0f;
        b[i] = 1.0f;
    }
}

int FlamethrowerPen_Init__FP4Moby(Moby *self)
{
    PenVars *vars = Construct(self->vars);

    self->anim->postAnim = FlamethrowerPen_PostAnimCallback__FP4Moby;
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 15, -1);
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer.player, &D_L01_002ABB88, &g_zeroVec3, 0.6f, 0.4f, 3.0f, 1);
    CopyMatrix(&vars->nozzle, &self->matrix);
    {
        unsigned int i;

        for (i = 0; i < JOINT_COUNT; i++) {
            vars->turn[i] = D_L01_003AAD30;
            vars->flamePhase[i] = 0.0f;
            vars->smokePhase[i] = 0.0f;
            vars->sparkPhase[i] = 0.0f;
        }
    }
    SetPairs(&vars->unk_D4[0], &vars->unk_D4[3]);
    vars->scorchDelay = 2;
    vars->sound = G_invalidSoundHandle;
    self->flags |= 0x40000;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(g_pActivePlayer.player->moby, &D_L01_003ACE30, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    if (D_L01_00254F90) {
        unsigned int i;

        for (i = 0; i < 3; i++)
            HUDHELP_ForgetHelpWasShown__Fi(D_L01_002ABBE0[i].id);
    }
    vars->cooldown = 0.0f;
    return 1;
}
