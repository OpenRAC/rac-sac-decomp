/* GCS_QueueCompleteLevel__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Requests completion code 4 with a delay of 75 frames in the level state.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0F51C8.c.
 */

typedef struct {
    char pad[0x44040];
    int i;
    float f;
} Big;

extern Big g_gcs;

void GCS_QueueCompleteLevel__Fv(void)
{
    Big *p = &g_gcs;
    p->i = 4;
    p->f = 75.0f;
}
