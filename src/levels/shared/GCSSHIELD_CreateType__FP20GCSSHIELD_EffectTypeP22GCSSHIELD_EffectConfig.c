/* GCSSHIELD_CreateType__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a shield type from its configuration: registers its two spark
 * emitters and builds the sphere the shield is drawn with.
 */

typedef struct {
    char pad_00[0xBC];
} GCSSHIELD_SparkEmitterConfig;

typedef struct {
    char pad_00[0x1C];
    GCSSHIELD_SparkEmitterConfig sparks[2];     /* 0x01C */
    char pad_194[4];
    int slices;                 /* 0x198 */
    int stacks;                 /* 0x19C */
    float field_1A0;            /* 0x1A0 */
    float field_1A4;            /* 0x1A4 */
    float field_1A8;            /* 0x1A8 */
} GCSSHIELD_EffectConfig;

typedef struct {
    unsigned int uv;            /* 0x00 */
    unsigned int color;         /* 0x04 */
    short x, y, z;              /* 0x08 */
    short pad_0E;
} DRAW_VertexUVColorPos;        /* 0x10 */

typedef struct {
    GCSSHIELD_EffectConfig *config;     /* 0x00 */
    char pad_04[0x10];
    DRAW_VertexUVColorPos *vertices;    /* 0x14 */
    int vertexCount;                    /* 0x18 */
} GCSSHIELD_EffectType;

extern void GCSSHIELD_SparkRegisterSystem__FP28GCSSHIELD_SparkEmitterConfig(GCSSHIELD_SparkEmitterConfig *config);
extern void GCSSHIELD_RefreshConfig__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig(GCSSHIELD_EffectType *type, GCSSHIELD_EffectConfig *config);
extern int DRAW_GetSphereVertexCount__Fii(int slices, int stacks);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(DRAW_VertexUVColorPos *vertices, int count, int slices, int stacks, float a, float b, float c);

/* Takes video memory when there is some left, main memory otherwise. */
static __inline__ void *AllocVertices(unsigned int size)
{
    void *memory = VRAM_Alloc__FUi(size);

    if (memory == 0 && size != 0) {
        memory = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return memory;
}

void GCSSHIELD_CreateType__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig(GCSSHIELD_EffectType *type, GCSSHIELD_EffectConfig *config)
{
    DRAW_VertexUVColorPos *vertices;
    unsigned int i;
    int count;

    type->config = config;
    for (i = 0; i < 2; i++) {
        GCSSHIELD_SparkRegisterSystem__FP28GCSSHIELD_SparkEmitterConfig(&config->sparks[i]);
    }
    GCSSHIELD_RefreshConfig__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig(type, config);
    count = DRAW_GetSphereVertexCount__Fii(config->slices, config->stacks);
    vertices = AllocVertices(count * sizeof(DRAW_VertexUVColorPos));
    DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(vertices, count, config->slices, config->stacks,
        config->field_1A0, config->field_1A4, config->field_1A8);
    type->vertices = vertices;
    type->vertexCount = count;
}
