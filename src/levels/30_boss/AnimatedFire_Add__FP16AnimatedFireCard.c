/* AnimatedFire_Add__FP16AnimatedFireCard -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a fire card to a randomly chosen batch of the shared fire effect.
 */

typedef struct AnimatedFireCard {
    float x, y, z;                  /* 0x00 */
    float width;                    /* 0x0C */
    float height;                   /* 0x10 */
    unsigned int color;             /* 0x14 */
    struct AnimatedFireCard *next;  /* 0x18 */
    struct AnimatedFireCard *previous; /* 0x1C */
} AnimatedFireCard;

typedef struct AnimatedFire {
    char pad_00[8];
    AnimatedFireCard batches[32];   /* 0x008 */
    int frame;                      /* 0x408 */
    int count;                      /* 0x40C */
    unsigned int material;          /* 0x410 */
} AnimatedFire;

extern AnimatedFire D_L30_0039E8B0;

extern int rand(void);
extern void Add__12AnimatedFireP16AnimatedFireCardi(AnimatedFire *self, AnimatedFireCard *card, int index);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void AnimatedFire_Add__FP16AnimatedFireCard(AnimatedFireCard *card)
{
    Add__12AnimatedFireP16AnimatedFireCardi(&D_L30_0039E8B0, card, RandomInt(32));
}
