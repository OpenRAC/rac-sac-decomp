/* Spawn__15ArenaCartSiphonP7MATRIX4PC21ArenaCartSiphonConfig -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a siphon at a matrix: sets its timer from the config, finds the floor
 * below it and clears its three handles.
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

typedef struct ArenaCartSiphonConfig {
    int f00;                        /* 0x00 */
    unsigned int time;              /* 0x04 */
} ArenaCartSiphonConfig;

typedef struct ArenaCartSiphon {
    char pad_00[0x0C];
    const ArenaCartSiphonConfig *config;    /* 0x0C */
    MATRIX4 matrix;                 /* 0x10 */
    VEC4 floorPos;                  /* 0x50 */
    int handles[3];                 /* 0x60 */
    unsigned int hasEffect;         /* 0x6C */
    unsigned int timer;             /* 0x70 */
} ArenaCartSiphon;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void CopyPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Spawn__15ArenaCartSiphonP7MATRIX4PC21ArenaCartSiphonConfig(ArenaCartSiphon *self,
    MATRIX4 *matrix, const ArenaCartSiphonConfig *config)
{
    int i;

    self->config = config;
    self->hasEffect = config->time;
    self->timer = (unsigned int)(config->time * 0.33f);
    CopyMatrix(&self->matrix, matrix);
    CopyPoint(&self->floorPos, &self->matrix.row[3]);
    GU_ClampToFloor__FP4VEC3fPfb(&self->floorPos, 50.0f, 0, 1);
    for (i = 0; i < 3; i++) {
        self->handles[i] = 0;
    }
}
