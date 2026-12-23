/* GCS_LoadRailPayload__FP9GCS_CurvePC5Curve -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the payloads named by the points of a rail (waves, checkpoints, loop
 * markers, help texts) and links each one to its curve point.
 */

typedef struct GCS_Payload {
    struct GCS_Payload *next;           /* 0x00 */
} GCS_Payload;

typedef struct GCS_CurvePoint {
    char pad_00[0x34];
    GCS_Payload *payloads;              /* 0x34 */
} GCS_CurvePoint;

typedef struct GCS_Curve {
    GCS_CurvePoint *points;             /* 0x00 */
} GCS_Curve;

typedef struct CurvePoint {
    char pad_00[0x0C];
    const float *data;                  /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[0x04];
    const CurvePoint *points;           /* 0x04 */
    char pad_08[0x0C];
    unsigned short count;               /* 0x14 */
} Curve;

typedef struct GCS_WaveConfig {
    char pad_00[0x9C];
} GCS_WaveConfig;

typedef struct GCS_WaveEntry {
    int id;                             /* 0x00 */
    char pad_04[0x08];
} GCS_WaveEntry;

typedef struct GCS {
    char pad_00000[0x441B0];
    int startPoint;                     /* 0x441B0 */
} GCS;

extern GCS g_gcs;
extern GCS_WaveConfig D_L24_00378EB0[];
extern GCS_WaveEntry D_L24_0039FEB4[];

extern float floorf(float x);
extern GCS_Payload *GCS_EndLevelPayloadCreate__Fv(void);
extern GCS_Payload *GCS_RegenPayloadCreate__Fv(void);
extern GCS_Payload *GCS_CheckpointPayloadCreate__Fv(void);
extern GCS_Payload *GCS_DisplayControlHelpPayloadCreate__Fi(int page);
extern GCS_Payload *GCS_LoopStartCheckpointPayloadCreate__Fv(void);
extern GCS_Payload *GCS_LoopEndCheckpointPayloadCreate__Fv(void);
extern GCS_Payload *GCS_WavePayloadCreate__FPC14GCS_WaveConfig(const GCS_WaveConfig *config);

static __inline__ void AddPayload(GCS_CurvePoint *point, GCS_Payload *payload)
{
    payload->next = point->payloads;
    point->payloads = payload;
}

static __inline__ int Min(int a, int b)
{
    return a <= b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a >= b ? a : b;
}

static __inline__ int WaveExists(int wave)
{
    return D_L24_0039FEB4[wave].id != -1;
}

void GCS_LoadRailPayload__FP9GCS_CurvePC5Curve(GCS_Curve *rail, const Curve *curve)
{
    int count = curve->count;
    const CurvePoint *source = curve->points;
    GCS_CurvePoint *points = rail->points;
    int i;

    for (i = 0; i < count; i++) {
        const CurvePoint *from = &source[i];
        GCS_CurvePoint *point = &points[i];

        if (from->data != 0) {
            switch ((int)floorf(from->data[0] + 0.5f)) {
            case -1000:
                AddPayload(point, GCS_EndLevelPayloadCreate__Fv());
                break;
            case -999:
                AddPayload(point, GCS_RegenPayloadCreate__Fv());
                break;
            case -998:
                AddPayload(point, GCS_CheckpointPayloadCreate__Fv());
                break;
            case -997:
                g_gcs.startPoint = i;
                break;
            case -996:
                AddPayload(point, GCS_DisplayControlHelpPayloadCreate__Fi(0));
                break;
            case -995:
                AddPayload(point, GCS_LoopStartCheckpointPayloadCreate__Fv());
                break;
            case -994:
                AddPayload(point, GCS_LoopEndCheckpointPayloadCreate__Fv());
                break;
            case -993:
                AddPayload(point, GCS_DisplayControlHelpPayloadCreate__Fi(1));
                break;
            default: {
                int wave = Max(Min(0x3FF, (int)from->data[0]), 0);

                if (wave != 0 && WaveExists(wave))
                    AddPayload(point, GCS_WavePayloadCreate__FPC14GCS_WaveConfig(&D_L24_00378EB0[wave]));
                break;
            }
            }
        }
    }
}
