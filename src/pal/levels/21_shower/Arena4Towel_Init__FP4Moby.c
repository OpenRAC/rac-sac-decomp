/* Arena4Towel_Init__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a towel of the shower arena up with its first animation; a towel that is
 * already folded starts at the end of it and plays it backwards.
 */

typedef struct MobyAnimTrack {
    float time;                     /* 0x00 */
    char pad_04[0x1C];
} MobyAnimTrack;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
    char pad_14[0x3C];
    MobyAnimTrack track[2];         /* 0x50 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);

static __inline__ void SetAnimTime(Moby *moby, float time)
{
    moby->anim->track[(moby->flags >> 8) & 1].time = time;
}

int Arena4Towel_Init__FP4Moby(Moby *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    self->timer = 150.0f;
    self->unk_68 = 0xFFFFFFFF;
    self->flags |= 0x80;
    if (self->mode == 1) {
        self->anim->speed = -1.0f;
        SetAnimTime(self, MOBY_GetMobyAnimDuration__FPC4MobyUi(self, MOBY_GetMobyAnim__FPC4Moby(self)));
    }
    return 1;
}
