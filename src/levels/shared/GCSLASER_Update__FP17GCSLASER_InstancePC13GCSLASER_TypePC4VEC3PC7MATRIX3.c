/* GCSLASER_Update__FP17GCSLASER_InstancePC13GCSLASER_TypePC4VEC3PC7MATRIX3 -- 1744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one laser: grows or fades the beam, draws its layers, its trail and
 * the flares at its end, and damages the ship when the swept beam hits it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 basis;
    VEC3 position;
} MATRIX43;

typedef struct UV {
    float u, v;
} UV;

typedef struct MU_OscillatorVector {
    float x, y;
} MU_OscillatorVector;

typedef struct GCS_HitInfo {
    int unk_00;                             /* 0x00 */
    float damage;                           /* 0x04 */
} GCS_HitInfo;

typedef struct GCSLASER_Layer {
    int unk_00;                             /* 0x00 */
    unsigned int flags;                     /* 0x04 */
    UV tiling;                              /* 0x08 */
    UV scroll;                              /* 0x10 */
    float radius;                           /* 0x18 */
    unsigned int texture;                   /* 0x1C */
} GCSLASER_Layer;

typedef struct FLARE_ClusterConfig {
    char pad_00[0x4C];
} FLARE_ClusterConfig;

typedef struct FLARE_Cluster {
    char pad_00[0x18];
} FLARE_Cluster;

typedef struct GCSLASER_Config {
    char pad_000[0xC];
    float radius;                           /* 0x00C */
    float damageInterval;                   /* 0x010 */
    GCS_HitInfo hitInfo;                    /* 0x014 */
    const GCSLASER_Layer *layers;           /* 0x01C */
    int layerCount;                         /* 0x020 */
    char pad_024[0x4];
    UV scrollSpeed;                         /* 0x028 */
    float width;                            /* 0x030 */
    UV scrollPeriod;                        /* 0x034 */
    char pad_03C[0x28];
    float trailSpeed;                       /* 0x064 */
    char pad_068[0xC];
    unsigned int flareTexture;              /* 0x074 */
    char pad_078[0x4];
    FLARE_ClusterConfig flares[2];          /* 0x07C */
    float chargeSpeed;                      /* 0x114 */
    float growSpeed;                        /* 0x118 */
    float fadeSpeed;                        /* 0x11C */
} GCSLASER_Config;

typedef struct GCSLASER_Type {
    const GCSLASER_Config *config;          /* 0x00 */
    const struct DRAW_VertexUVPos *vertices; /* 0x04 */
    unsigned int vertexCount;               /* 0x08 */
} GCSLASER_Type;

typedef struct GCSLASER_Instance {
    UV scroll;                              /* 0x00 */
    MU_OscillatorVector sway[3];            /* 0x08 */
    MU_OscillatorVector swayStep[3];        /* 0x20 */
    char pad_38[0x18];
    int trail;                              /* 0x50 */
    float trailScroll;                      /* 0x54 */
    FLARE_Cluster flares[2];                /* 0x58 */
    VEC3 target;                            /* 0x88 */
    VEC3 lastTarget;                        /* 0x94 */
    int state;                              /* 0xA0 */
    float progress;                         /* 0xA4 */
    float damageTimer;                      /* 0xA8 */
} GCSLASER_Instance;

extern VEC3 D_L24_003A2EC8;

extern float sqrtf(float x);
extern float fmodf(float x, float y);

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *forward,
    const VEC3 *upHint, const VEC3 *fallback);

extern void MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX3fff(MATRIX3 *out, int op,
    const MATRIX3 *m, float x, float y, float z);

extern void DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVPos *vertices, unsigned int count, const MATRIX43 *matrix,
    const UV *offset, const UV *scale, unsigned int texture, unsigned int flags, int cullMode);

extern int GCSLASER_DrawTrail__FPC17GCSLASER_InstancePC4VEC3fPC15GCSLASER_ConfigfPC7MATRIX3(
    const GCSLASER_Instance *self, const VEC3 *direction, float length,
    const GCSLASER_Config *config, float fade, const MATRIX3 *basis);

extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(FLARE_Cluster *flares,
    const FLARE_ClusterConfig *configs, int count);

extern struct DRAW_VertexUVColorPosF *FLARE_DrawBegin__Fii(int layer, int count);

extern void FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    struct DRAW_VertexUVColorPosF *vertices, const FLARE_Cluster *flares,
    const FLARE_ClusterConfig *configs, int count, float fade, const VEC3 *up, const VEC3 *left,
    const VEC3 *forward, const VEC3 *position, unsigned int texture);

extern void FLARE_DrawEnd__FiiUi(int layer, int count, unsigned int texture);

extern int IntersectSphereWithCapsule__FPfPC4VEC3fT1T1ff(float *hitAt, const VEC3 *center,
    float radius, const VEC3 *start, const VEC3 *direction, float length, float capsuleRadius);

extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id,
    const VEC3 *position);

extern void GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(const VEC3 *position, const VEC3 *direction,
    const GCS_HitInfo *info);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = (a->x + b->x) * 0.5f;
    out->y = (a->y + b->y) * 0.5f;
    out->z = (a->z + b->z) * 0.5f;
}

static __inline__ float VEC_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ const VEC3 *Left(const MATRIX3 *m)
{
    return &m->row[1];
}

static __inline__ const VEC3 *Forward(const MATRIX3 *m)
{
    return &m->row[2];
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX3 *out, const VEC3 *forward, const VEC3 *upHint,
    const VEC3 *fallback)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[1], forward, upHint, fallback);
    VEC_Copy(&out->row[2], forward);
}

/* Turns each oscillator by its own step. */
static __inline__ void UpdateOscillators(MU_OscillatorVector *value,
    const MU_OscillatorVector *end, const MU_OscillatorVector *step)
{
    do {
        float x = step->x * value->x - step->y * value->y;
        float y = step->x * value->y + step->y * value->x;

        value->x = x;
        value->y = y;
        value++;
        step++;
    } while (value != end);
}

/* Draws the flares where the beam ends. */
static __inline__ void DrawFlares(GCSLASER_Instance *self, const GCSLASER_Config *config,
    const VEC3 *origin, const VEC3 *beam, float reach, float fade,
    const VEC3 *up, const VEC3 *left, const VEC3 *forward)
{
    VEC3 end;
    unsigned int texture;
    struct DRAW_VertexUVColorPosF *vertices;

    VEC_AddScaled(&end, origin, beam, reach);
    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(self->flares, config->flares, 2);
    texture = config->flareTexture;
    vertices = FLARE_DrawBegin__Fii(1, 2);
    if (vertices != 0) {
        FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
            vertices, self->flares, config->flares, 2, fade, up, left, forward, &end, texture);
        FLARE_DrawEnd__FiiUi(1, 2, texture);
    }
}

void GCSLASER_Update__FP17GCSLASER_InstancePC13GCSLASER_TypePC4VEC3PC7MATRIX3(
    GCSLASER_Instance *self, const GCSLASER_Type *type, const VEC3 *origin, const MATRIX3 *camera)
{
    const GCSLASER_Config *config = type->config;
    float reach = 1.0f;
    float fade = 1.0f;
    float length;
    float sweep;
    int swept;
    VEC3 beam;
    VEC3 direction;
    MATRIX3 basis;

    switch (self->state) {
    case 0:
        return;
    case 1:
        self->progress += config->chargeSpeed;
        if (self->progress < 1.0f) {
            reach = 0.0f;
            break;
        }
        self->progress = 0.0f;
        self->state = 2;
        /* fall through */
    case 2:
        self->progress += config->growSpeed;
        if (self->progress < 1.0f) {
            reach = self->progress;
        } else {
            self->state = 3;
        }
        break;
    case 3:
        break;
    case 4:
        self->progress += config->fadeSpeed;
        if (!(self->progress < 1.0f)) {
            self->state = 0;
            return;
        }
        fade = 1.0f - self->progress;
        break;
    }

    {
        float width = config->width * fade;

        self->scroll.u = fmodf(self->scroll.u + config->scrollSpeed.u, config->scrollPeriod.u);
        self->scroll.v = fmodf(self->scroll.v + config->scrollSpeed.v, config->scrollPeriod.v);
        self->trailScroll = fmodf(self->trailScroll + config->trailSpeed, 1.0f);

        {
            const struct DRAW_VertexUVPos *vertices = type->vertices;
            unsigned int vertexCount = type->vertexCount;
            const GCSLASER_Layer *layers = config->layers;
            float halfLength;
            int layerCount;
            int i;

            VEC_Sub(&beam, &self->target, origin);
            length = VEC_Length(&beam);
            VEC_Scale(&direction, &beam, 1.0f / length);
            MakeLookAt(&basis, &direction, &camera->row[1], &camera->row[0]);
            halfLength = reach * 0.5f * length;

            layerCount = config->layerCount;
            for (i = 0; i < layerCount; i++) {
                const GCSLASER_Layer *layer = &layers[i];
                UV offset;
                UV tiling;
                MATRIX43 matrix;
                float radius = layer->radius * width;

                offset.u = self->scroll.u * layer->scroll.u;
                offset.v = self->scroll.v * layer->scroll.v;
                tiling.u = layer->tiling.u;
                tiling.v = layer->tiling.v * halfLength;
                MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX3fff(&matrix.basis, 0, &basis,
                    radius, radius, halfLength);
                VEC_AddScaled(&matrix.position, origin, &basis.row[2], halfLength);
                DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
                    vertices, vertexCount, &matrix, &offset, &tiling, layer->texture, layer->flags, 2);
            }
        }
    }

    UpdateOscillators(self->sway, &self->sway[3], self->swayStep);

    {
        VEC3 path;
        VEC3 pathDirection;

        VEC_Sub(&path, &self->target, &self->lastTarget);
        sweep = VEC_Length(&path);
        if (sweep > 0.0009765625f) {
            VEC_Scale(&pathDirection, &path, 1.0f / sweep);
            swept = 1;
            self->trail = GCSLASER_DrawTrail__FPC17GCSLASER_InstancePC4VEC3fPC15GCSLASER_ConfigfPC7MATRIX3(
                self, &pathDirection, sweep, config, fade, &basis);
        } else {
            swept = 0;
        }

        DrawFlares(self, config, origin, &beam, reach, fade,
            &basis.row[0], Left(&basis), Forward(&basis));

        self->damageTimer -= 1.0f;
        if (swept && self->damageTimer <= 0.0f) {
            VEC3 start;
            float skipped = sweep * (1.0f - fade);
            float hitAt;

            VEC_AddScaled(&start, &self->lastTarget, &pathDirection, skipped);
            if (IntersectSphereWithCapsule__FPfPC4VEC3fT1T1ff(&hitAt, &D_L24_003A2EC8, 0.0f, &start,
                    &pathDirection, sweep - skipped, config->radius)) {
                VEC3 hit;
                VEC3 middle;

                VEC_AddScaled(&hit, &start, &pathDirection, hitAt);
                VEC_Middle(&middle, &hit, &D_L24_003A2EC8);
                GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(10, &middle);
                GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(&hit, &pathDirection, &config->hitInfo);
                self->damageTimer = config->damageInterval;
            }
        }
    }
}
