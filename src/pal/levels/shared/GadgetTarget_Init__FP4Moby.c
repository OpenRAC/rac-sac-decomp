/* GadgetTarget_Init__FP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a gadget target: a random time before it moves, its size and its first state.
 */

typedef struct Moby {
    char pad0[0x45];
    unsigned char state;
    char pad46[0x12];
    float *moveTime;
    char pad5C[0x1A];
    unsigned char radius;
} Moby;

extern unsigned int g_frameCount;
extern int G_levelId;
extern int rand(void);

static __inline__ float RandomFloat(float range)
{
    return (float)rand() * 4.656613e-10f * range;
}

static __inline__ float RandomRange(float low, float high)
{
    return RandomFloat(high - low) + low;
}

int GadgetTarget_Init__FP4Moby(Moby *moby)
{
    float *moveTime = moby->moveTime;

    *moveTime = g_frameCount + RandomRange(8.0f, 18.0f);
    if (G_levelId == 22)
        moby->radius = 90;
    else
        moby->radius = 60;
    switch (moby->state) {
    case 0:
        moby->state = 12;
        break;
    case 1:
        moby->state = 15;
        break;
    case 2:
        moby->state = 13;
        break;
    case 3:
        moby->state = 11;
        break;
    case 4:
        moby->state = 0;
        break;
    }
    return 1;
}
