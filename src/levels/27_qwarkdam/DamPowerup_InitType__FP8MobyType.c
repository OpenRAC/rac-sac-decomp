/* DamPowerup_InitType__FP8MobyType -- 928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the powerup's glow and shell spheres, registers its particle
 * material, gives every form the shared collision sphere and records which
 * powerup kind each form is.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    unsigned int uv;            /* 0x0 */
    unsigned int color;         /* 0x4 */
    short x;                    /* 0x8 */
    short y;                    /* 0xA */
    short z;                    /* 0xC */
} DRAW_VertexUVColorPos;

typedef struct {
    unsigned short u;           /* 0x0 */
    unsigned short v;           /* 0x2 */
    short x;                    /* 0x4 */
    short y;                    /* 0x6 */
    short z;                    /* 0x8 */
} DRAW_VertexUVPos;

typedef struct {
    int type;                   /* 0x00 */
    VEC3 center;                /* 0x04 */
    int field_10;
    float radius;               /* 0x14 */
} CollisionSphere;

typedef struct {
    unsigned char count;        /* 0x0 */
    CollisionSphere *spheres;   /* 0x4 */
} CollisionInfo;

typedef struct {
    char pad_00[0xC];
    CollisionInfo *collision;   /* 0x0C */
    CollisionInfo *hitCollision; /* 0x10 */
    char pad_14[0xC];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;     /* 0x48 */
} MobyType;

typedef struct {
    int id[2];
} SoundHandle;

extern const VEC3 g_zeroVec3;
extern int g_ParticleTextureHandles[];
extern struct {
    DRAW_VertexUVColorPos *verts;
} D_L27_0020BA4C;
extern DRAW_VertexUVPos *D_L27_0020BA50;
extern int D_L27_0020BA54;
extern int D_L27_0020BA58;
extern const unsigned int D_L27_00242A48[4];
extern SoundHandle D_L27_00341028;
extern CollisionSphere D_L27_00342498;
extern CollisionInfo D_L27_003424C0;
extern int D_L27_003424C8[];

extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int DRAW_GetSphereVertexCount__Fii(int rows, int columns);
extern void DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(DRAW_VertexUVColorPos *verts, int count, int rows, int columns, float from, float to, float power);
extern void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(DRAW_VertexUVPos *verts, int count, int rows, int columns, float from, float to);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(int handle);
extern void LOADER_FindSound__FUiUi(SoundHandle *out, unsigned int bank, unsigned int sound);

static __inline__ void *AllocOrNull(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ void AllocVerts(void **verts, unsigned int size)
{
    *verts = VRAM_Alloc__FUi(size);
    if (*verts == 0) {
        *verts = AllocOrNull(size);
    }
}

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

void DamPowerup_InitType__FP8MobyType(MobyType *self)
{
    SoundHandle sound;
    int count;
    int i;

    count = DRAW_GetSphereVertexCount__Fii(6, 20);
    D_L27_0020BA54 = count;
    AllocVerts((void **)&D_L27_0020BA4C.verts, count * sizeof(DRAW_VertexUVColorPos));
    DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(D_L27_0020BA4C.verts, count, 6, 20, 0.0f, 1.57079637f, 10.0f);
    for (i = 0; i < count; i++) {
        float height;
        unsigned char atRim;

        height = D_L27_0020BA4C.verts[i].z * 3.05185094e-05f;
        D_L27_0020BA4C.verts[i].color = MU_LerpColor__FUiUif(0xFFFF0000, 0x11FFFFFF, height);
        atRim = IsNearZero(height);
        if (atRim) {
            D_L27_0020BA4C.verts[i].color &= 0xFFFFFF;
        }
    }

    AllocVerts((void **)&D_L27_0020BA50, count * sizeof(DRAW_VertexUVPos));
    DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(D_L27_0020BA50, count, 6, 20, 0.0f, 1.57079637f);

    D_L27_0020BA58 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 3, 10, 0));

    D_L27_00342498.center.y = 2.0f;
    D_L27_00342498.radius = 2.0f;
    D_L27_00342498.type = 0;
    D_L27_00342498.center.x = g_zeroVec3.x;
    D_L27_00342498.center.z = g_zeroVec3.z;
    D_L27_003424C0.count = 1;
    D_L27_003424C0.spheres = &D_L27_00342498;
    {
        unsigned int form;

        for (form = 0; form < self->numForms; form++) {
            self->forms[form].collision = &D_L27_003424C0;
            self->forms[form].hitCollision = &D_L27_003424C0;
        }
    }
    {
        unsigned int form;
        unsigned int kind;

        for (form = 0; form < self->numForms; form++) {
            for (kind = 0; kind < 4; kind++) {
                if (self->forms[form].id == D_L27_00242A48[kind]) {
                    D_L27_003424C8[form] = kind;
                }
            }
        }
    }
    LOADER_FindSound__FUiUi(&sound, 0x6DBE0EA3, 0xA0F9B032);
    D_L27_00341028 = sound;
}
