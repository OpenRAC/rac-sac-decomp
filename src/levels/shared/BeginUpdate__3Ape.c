/* BeginUpdate__3Ape -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a frame: steps the random generator, counts the frame and stores the
 * frame time, kept between zero and four frames, adding it to the running time.
 * The value of the random step is not used.
 * As in the original code, the limit of four frames is computed again each time it
 * is needed.
 */

struct ApeRandom;

typedef struct AglGlobals {
    char pad_00[0x34];
    float frameTime;            /* 0x34 */
} AglGlobals;

typedef struct Ape {
    int frame;                  /* 0x00 */
    float dt;                   /* 0x04 */
    char pad_08[4];
    float frameRate;            /* 0x0C */
    float time;                 /* 0x10 */
} Ape;

#define MIN(a, b) ((b) <= (a) ? (b) : (a))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern unsigned char g_apeRandom[];
extern AglGlobals gaglGlobals;
extern unsigned int _GetNextInt__9ApeRandom(struct ApeRandom *random);
extern Ape *Inst__3Ape(void);

static __inline__ float GetFrameRate(void)
{
    return Inst__3Ape()->frameRate;
}

int BeginUpdate__3Ape(Ape *self)
{
    AglGlobals *agl = &gaglGlobals;
    float dt;

    _GetNextInt__9ApeRandom((struct ApeRandom *)g_apeRandom);
    Inst__3Ape()->frame++;
    dt = agl->frameTime;
    dt = MAX(MIN(dt, 4.0f / GetFrameRate()), 0.0f);
    Inst__3Ape()->dt = dt;
    Inst__3Ape()->time += dt;
    return 1;
}
