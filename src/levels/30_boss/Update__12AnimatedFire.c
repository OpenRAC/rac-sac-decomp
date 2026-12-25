/* Update__12AnimatedFire -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the texture animation of the fire back by one of its 32 frames.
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

void Update__12AnimatedFire(AnimatedFire *self)
{
    self->frame = (self->frame + 31) % 32;
}
