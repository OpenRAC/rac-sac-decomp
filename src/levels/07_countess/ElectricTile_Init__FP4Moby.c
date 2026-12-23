/* ElectricTile_Init__FP4Moby -- 1552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an electric tile: picks at random which way its arc crosses the tile, places the two ends near
 * opposite edges, then spreads the four arc points between them with some jitter, kept inside the tile.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct ElectricTile {
    float points[4][3];            /* 0x00 */
    int pad_30;
    unsigned char alongRight;   /* 0x34 */
    int sound;                  /* 0x38 */
} ElectricTile;

typedef struct Moby {
    VEC3 right;                 /* 0x00 */
    float pad_0C;
    char pad_10[0x10];
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    ElectricTile *vars;         /* 0x58 */
} Moby;

extern int rand(void);
extern int G_invalidSoundHandle;
/* Settings shared by the electric tiles. */
typedef struct ElectricTileSettings {
    float jitter;               /* 0x00, largest offset of an arc point */
} ElectricTileSettings;

extern ElectricTileSettings D_L07_0025B1E8;

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.65661287e-10f);
}

static __inline__ void AddScaled(float *out, const float *a, const float *b, float scale)
{
    out[0] = a[0] + b[0] * scale;
    out[1] = a[1] + b[1] * scale;
    out[2] = a[2] + b[2] * scale;
}

static __inline__ void Copy(float *out, const VEC3 *a)
{
    out[0] = a->x;
    out[1] = a->y;
    out[2] = a->z;
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low) return low;
    if (*high < *value) return high;
    return value;
}

static __inline__ float Clamp(float *value, float low, float high)
{
    return *ClampRef(value, &low, &high);
}

int ElectricTile_Init__FP4Moby(Moby *self)
{
    ElectricTile *tile = self->vars;
    unsigned int i;

    self->mode = 1;
    tile->alongRight = rand() & 1;
    if (tile->alongRight) {
        Copy(tile->points[0], &self->pos);
        AddScaled(tile->points[0], tile->points[0], &self->right.x, 0.3f);
        AddScaled(tile->points[0], tile->points[0], &self->forward.x, RandomRange(-0.3f, 0.3f));
        Copy(tile->points[3], &self->pos);
        AddScaled(tile->points[3], tile->points[3], &self->right.x, -0.3f);
        AddScaled(tile->points[3], tile->points[3], &self->forward.x, RandomRange(-0.3f, 0.3f));
    } else {
        Copy(tile->points[0], &self->pos);
        AddScaled(tile->points[0], tile->points[0], &self->forward.x, 0.3f);
        AddScaled(tile->points[0], tile->points[0], &self->right.x, RandomRange(-0.3f, 0.3f));
        Copy(tile->points[3], &self->pos);
        AddScaled(tile->points[3], tile->points[3], &self->forward.x, -0.3f);
        AddScaled(tile->points[3], tile->points[3], &self->right.x, RandomRange(-0.3f, 0.3f));
    }
    for (i = 0; i < 4; i++) {
        float *point = tile->points[i];
        float t = i * 0.25f;

        point[0] = (tile->points[3][0] - tile->points[0][0]) * t + tile->points[0][0];
        point[1] = (tile->points[3][1] - tile->points[0][1]) * t + tile->points[0][1];
        point[2] = (tile->points[3][2] - tile->points[0][2]) * t + tile->points[0][2];
        AddScaled(point, point, &self->forward.x, RandomRange(-D_L07_0025B1E8.jitter, D_L07_0025B1E8.jitter));
        AddScaled(point, point, &self->right.x, RandomRange(-D_L07_0025B1E8.jitter, D_L07_0025B1E8.jitter));
        tile->points[i][0] = Clamp(&tile->points[i][0], self->pos.x + -0.3f, self->pos.x + 0.3f);
        tile->points[i][2] = Clamp(&tile->points[i][2], self->pos.z + -0.3f, self->pos.z + 0.3f);
        tile->points[i][1] = self->pos.y;
    }
    tile->sound = G_invalidSoundHandle;
    return 1;
}
