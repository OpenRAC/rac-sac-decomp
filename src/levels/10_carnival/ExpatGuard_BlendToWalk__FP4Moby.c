/* ExpatGuard_BlendToWalk__FP4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the guard to one of its two walk animations, 3 and 0x13. Animation 3 follows 0x13
 * when that is nearly over, and after 3 one of the two is picked at random. In every other
 * case the pick is random too and starts at a random time.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct GuardData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
} GuardData;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    GuardData *data;                /* 0x58 */
} Moby;

extern int rand(void);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby)
{
    GuardData *data = moby->data;
    float start = 0.0f;

    if (data->anim == 0x13
        && MOBY_GetMobyAnimTime__FPC4Moby(moby) > MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, data->anim) * 0.9f) {
        data->anim = 3;
    } else if (data->anim == 3) {
        data->anim = RandomInt(4) ? 3 : 0x13;
    } else {
        float duration;

        if (RandomInt(4) == 0) {
            data->anim = 0x13;
            duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 0x13);
        } else {
            data->anim = 3;
            duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 3);
        }
        start = duration * (rand() * (1.0f / 2147483648.0f));
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, data->anim, 0.3f, 0, 1, start);
    moby->anim->speed = 1.3f;
}
