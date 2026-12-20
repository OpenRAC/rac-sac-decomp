/* GCS_WavePayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F5EB8.c (commit 3470a58cb).
 */

typedef struct GCS_CurvePoint {
    unsigned char data[0x38];
} GCS_CurvePoint;

typedef struct M2c_PayloadState M2c_PayloadState;
typedef struct GCS_Payload GCS_Payload;

struct M2c_PayloadState {
    unsigned char pad00[8];
    void (*update)(M2c_PayloadState *state, int point_index);
};

struct GCS_Payload {
    GCS_Payload *next;
    int kind;
    void (*update)(GCS_Payload *payload, GCS_CurvePoint *step);
    M2c_PayloadState *state;
};

extern GCS_CurvePoint *D_L24_0035EE7C;

void GCS_WavePayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(GCS_Payload *payload, const GCS_CurvePoint *step)
{
    M2c_PayloadState *state = payload->state;
    int point_index = step - D_L24_0035EE7C;

    state->update(state, point_index);
}
