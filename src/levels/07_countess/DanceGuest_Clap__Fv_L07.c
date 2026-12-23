/* DanceGuest_Clap__Fv -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the applause sound and starts the clapping animation of every idle
 * guest, each from a random point in the first quarter of the animation.
 */

typedef struct MobyType {
    char pad_00[0x20];
    unsigned int id;                    /* 0x20 */
    char pad_24[0x10];
} MobyType;

typedef struct GuestLinks {
    int disabled;                       /* 0x00 */
} GuestLinks;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;                 /* 0x44 */
    unsigned char mode;                 /* 0x45 */
    char pad_46[0xE];
    GuestLinks *params;                 /* 0x54 */
    char pad_58[0x28];
} Moby;

typedef struct GuestList {
    int unk_00;
    MobyType *types;                    /* 0x04 */
    int unk_08;
    Moby *mobys;                        /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;                 /* 0x3C */
} GuestList;

extern GuestList *D_L07_0025B0DC;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void DanceGuest_Clap__Fv(void)
{
    unsigned int i;

    if (D_L07_0025B0DC != 0) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x41DBF641, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < D_L07_0025B0DC->count; i++) {
            Moby *guest = &D_L07_0025B0DC->mobys[i];

            if (guest->params->disabled == 0) {
                if (D_L07_0025B0DC->types[guest->form].id == 0xFF05D552) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(guest, 3, 0.125f, 1, 1,
                        RandomFloat(0.0f, MOBY_GetMobyAnimDuration__FPC4MobyUi(guest, 3) * 0.25f));
                } else {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(guest, 2, 0.125f, 1, 1,
                        RandomFloat(0.0f, MOBY_GetMobyAnimDuration__FPC4MobyUi(guest, 2) * 0.25f));
                }
                guest->mode = 2;
            }
        }
    }
}
