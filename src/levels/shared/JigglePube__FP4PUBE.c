/* JigglePube__FP4PUBE -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every point of a strand by a common random drift plus a small random
 * jitter of its own. Short strands use a wider jitter than long ones.
 * Ported from OpenRAC/rac5-sm-decomp src/boot/JigglePube__FP4PUBE.c.
 */

typedef struct {
    short x, y, z;
} PubePoint;

typedef struct {
    unsigned int count; /* 0x00 */
    char pad_04[0xC];   /* 0x04 */
    PubePoint pts[40];  /* 0x10 */
} PUBE;

extern int rand(void);

void JigglePube__FP4PUBE(PUBE *p)
{
    float dx, dy;

    dx = (float)((rand() >> 4) % 1000) / 500.0f - 0.9f;
    dy = (float)((rand() >> 4) % 1000) / 500.0f - 0.9f;
    if (p->count < 12) {
        unsigned int i;

        for (i = 0; i < p->count; i++) {
            float jx, jy;

            jx = (float)((rand() >> 4) % 1000) / 500.0f - 0.5f;
            jy = (float)((rand() >> 4) % 1000) / 500.0f - 0.5f;
            p->pts[i].x += (short)(dx + jx);
            p->pts[i].y += (short)(dy + jy);
        }
    } else {
        unsigned int i;

        for (i = 0; i < p->count; i++) {
            float jx, jy;

            jx = (float)((rand() >> 4) % 1000) / 1000.0f - 0.25f;
            jy = (float)((rand() >> 4) % 1000) / 1000.0f - 0.25f;
            p->pts[i].x += (short)(dx + jx);
            p->pts[i].y += (short)(dy + jy);
        }
    }
}
