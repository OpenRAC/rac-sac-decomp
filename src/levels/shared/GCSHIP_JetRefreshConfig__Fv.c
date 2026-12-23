/* GCSHIP_JetRefreshConfig__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reloads the jet effect settings and places both jets on the ship from
 * their configured angles and offsets.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCS_Jet {
    MATRIX43 matrix; /* 0x00 */
    char pad_30[0x98];
} GCS_Jet;

typedef struct GCS_JetConfig {
    int unk_00;
    float yaw;   /* 0x04 */
    float pitch; /* 0x08 */
    VEC3 offset; /* 0x0C */
} GCS_JetConfig;

extern char D_L24_0035DE68[];
extern GCS_Jet D_L24_003A5E20[2];
extern GCS_JetConfig D_L24_0025C918[2];
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(void *config);
extern void VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(void *out, float yaw, float pitch);
extern void MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y,
                                                                   float z);

static __inline__ void SetVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Translate(MATRIX43 *m, const VEC3 *offset)
{
    MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(0, m, offset->x, offset->y, offset->z);
}

void GCSHIP_JetRefreshConfig__Fv(void)
{
    int i;

    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035DE68);
    for (i = 0; i < 2; i++) {
        VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(&D_L24_003A5E20[i].matrix, D_L24_0025C918[i].yaw, D_L24_0025C918[i].pitch);
        SetVec(&D_L24_003A5E20[i].matrix.row[3], 0.0f, 0.0f, 0.0f);
        Translate(&D_L24_003A5E20[i].matrix, &D_L24_0025C918[i].offset);
    }
}
