/* GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config
 * -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration of a troupe and the reciprocals of its first two
 * values.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_11D580.c.
 */

typedef struct {
    char pad_00[0x34];
    const float *values;
    float inverse_first;
    char pad_3C[0x28];
    float inverse_second;
} Projection;

void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(void *object, void *parameters)
{
    Projection *projection = object;
    const float *values = parameters;

    projection->values = values;
    projection->inverse_first = 1.0f / values[0];
    projection->inverse_second = 1.0f / values[1];
}
