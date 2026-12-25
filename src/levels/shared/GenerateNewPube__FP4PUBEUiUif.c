/* GenerateNewPube__FP4PUBEUiUif -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a random curly line for the screen: it picks a start point and a heading
 * and adds short steps, with a sharper random turn at every bend-th point.
 */

typedef struct PubePoint {
    unsigned short x, y, z;
} PubePoint;

typedef struct PUBE {
    unsigned int count;             /* 0x00 */
    float life;                     /* 0x04 */
    char pad_08[8];
    PubePoint points[63];           /* 0x10 */
} PUBE;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);

void GenerateNewPube__FP4PUBEUiUif(PUBE *pube, unsigned int bend, unsigned int count, float life)
{
    unsigned int i;
    int x;
    int y;
    float angle;

    if (count >= 64) {
        count = 63;
    }
    pube->count = count;
    pube->life = life;
    x = rand() % 448 + 16;
    y = rand() % 240 + 16;
    angle = (float)(rand() % 628) / 100.0f;
    pube->points[0].x = x;
    pube->points[0].y = y;
    for (i = 1; i < count; i++) {
        if (i % bend == 0) {
            angle += (float)(rand() % 628) / 400.0f;
        } else {
            angle += (float)(rand() % 628) / 10000.0f - 0.0628f;
        }
        pube->points[i].x = pube->points[i - 1].x + (int)(cosf(angle) * 3.0f);
        pube->points[i].y = pube->points[i - 1].y + (int)(sinf(angle) * 3.0f);
    }
}
