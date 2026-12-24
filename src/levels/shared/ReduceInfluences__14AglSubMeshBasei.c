/* ReduceInfluences__14AglSubMeshBasei -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Limits every vertex to the given number of bone influences: clears the
 * bones and weights beyond the limit, drops tiny weights and rescales the
 * remaining ones so that the four weights add up to 255.
 */

typedef struct AglVertexWeights {
    unsigned char bone[4];          /* 0x0 */
    unsigned char weight[4];        /* 0x4 */
} AglVertexWeights;

typedef struct AglSubMeshBase {
    char pad_00[0x20];
    unsigned int numVertices;       /* 0x20 */
    char pad_24[0x10];
    AglVertexWeights *weights;      /* 0x34 */
} AglSubMeshBase;

void ReduceInfluences__14AglSubMeshBasei(AglSubMeshBase *self, int maxInfluences)
{
    AglVertexWeights *w;
    unsigned int i;

    if (maxInfluences == 4) {
        return;
    }
    w = self->weights;
    for (i = 0; i < self->numVertices; i++, w++) {
        unsigned int sum;

        if (maxInfluences < 2) {
            w->bone[1] = 0;
            w->weight[1] = 0;
        }
        if (maxInfluences < 3) {
            w->bone[2] = 0;
            w->weight[2] = 0;
        }
        if (maxInfluences < 4) {
            w->bone[3] = 0;
            w->weight[3] = 0;
        }
        if (w->weight[3] < 4) {
            w->weight[3] = 0;
        }
        if (w->weight[2] < 4) {
            w->weight[2] = 0;
        }
        if (w->weight[1] < 4) {
            w->weight[1] = 0;
        }
        sum = w->weight[0] + w->weight[1] + w->weight[2] + w->weight[3];
        w->weight[1] = w->weight[1] * 255 / sum;
        w->weight[2] = w->weight[2] * 255 / sum;
        w->weight[3] = w->weight[3] * 255 / sum;
        w->weight[0] = 255 - (w->weight[1] + w->weight[2] + w->weight[3]);
    }
}
