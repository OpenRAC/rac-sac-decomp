/* ElectroshockWave_Spawn__FPC4VEC3PC4VEC4UiUi -- 528 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates an electroshock wave at a position with the damage given and the
 * look of the wave type asked for.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct WaveConfig {
    float field_00;                         /* 0x00 */
    float field_04;                         /* 0x04 */
    float field_08;                         /* 0x08 */
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    float field_14;                         /* 0x14 */
    float field_18;                         /* 0x18 */
    float field_1C;                         /* 0x1C */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
} WaveConfig;

typedef struct WaveState {
    float field_00;                         /* 0x000 */
    float field_04;                         /* 0x004 */
    WaveConfig config;                      /* 0x008 */
    char pad_30[0x230];
    float field_260;                        /* 0x260 */
    float field_264;                        /* 0x264 */
    int field_268;                          /* 0x268 */
    float damage;                           /* 0x26C */
    unsigned int type;                      /* 0x270 */
} WaveState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    WaveState *state;                       /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern const WaveConfig D_L03_00295568;
extern const WaveConfig D_L03_00295590;
extern const WaveConfig D_L03_002955B8;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int group);

/* Builds a matrix from twelve values, a row at a time. */
static __inline__ void SetRows(MATRIX4 *m, float ux, float uy, float uz, float rx, float ry, float rz,
    float fx, float fy, float fz, float px, float py, float pz)
{
    m->row[2].x = ux;
    m->row[2].y = uy;
    m->row[2].z = uz;
    m->row[0].x = rx;
    m->row[0].y = ry;
    m->row[0].z = rz;
    m->row[1].x = fx;
    m->row[1].y = fy;
    m->row[1].z = fz;
    m->row[3].x = px;
    m->row[3].y = py;
    m->row[3].z = pz;
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

/* Builds a matrix from the rotation of another and a position. */
static __inline__ void SetMatrix(MATRIX4 *m, const MATRIX4 *rotation, const VEC3 *pos)
{
    SetRows(m, rotation->row[2].x, rotation->row[2].y, rotation->row[2].z,
        rotation->row[0].x, rotation->row[0].y, rotation->row[0].z,
        rotation->row[1].x, rotation->row[1].y, rotation->row[1].z,
        pos->x, pos->y, pos->z);
}

/* Gives the wave the look of its type and the timing of the short waves. */
static __inline__ void SetConfig(WaveState *state, const WaveConfig *config)
{
    state->config.field_00 = config->field_00;
    state->config.field_04 = config->field_04;
    state->config.field_08 = config->field_08;
    state->config.field_0C = config->field_0C;
    state->config.field_10 = config->field_10;
    state->config.field_14 = config->field_14;
    state->config.field_18 = config->field_18;
    state->config.field_1C = config->field_1C;
    state->config.field_20 = config->field_20;
    state->config.field_24 = config->field_24;
    state->field_260 = 0.125f;
    state->field_00 = 0.1f;
}

Moby *ElectroshockWave_Spawn__FPC4VEC3PC4VEC4UiUi(const VEC3 *pos, const VEC4 *rotation, unsigned int type, unsigned int damage)
{
    MATRIX4 matrix;
    Moby *wave;

    SetMatrix(&matrix, &g_identityMatrix, pos);
    wave = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xEA0FA0A2, 0, &matrix, 0);
    if (wave != 0) {
        WaveState *state = wave->state;

        state->damage = damage;
        state->field_00 = 0.5f;
        state->field_04 = 0.35f;
        state->field_260 = 0.25f;
        state->field_264 = 0.25f;
        state->field_268 = 0x28;
        state->type = type;
        switch (type) {
        case 0:
            SetConfig(state, &D_L03_00295568);
            break;
        case 1:
            SetConfig(state, &D_L03_00295590);
            break;
        case 2:
            SetConfig(state, &D_L03_002955B8);
            break;
        }
        wave->mode = 0;
    }
    return wave;
}
