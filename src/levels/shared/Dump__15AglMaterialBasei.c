/* Dump__15AglMaterialBasei -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the settings of a material on one line of the log: sort order,
 * textures, colours, flags, reference count and shader name.
 */

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct AglMaterialBase AglMaterialBase;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    const char *(*func)(void *self);
} VMethod;

struct AglMaterialBase {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0x14];
    unsigned int field_24;                  /* 0x24 */
    unsigned char numTexture;               /* 0x28 */
    unsigned char sortLayer;                /* 0x29 */
    unsigned int sortID;                    /* 0x2C */
    AVec4 diffuse;                          /* 0x30 */
    AVec4 specular;                         /* 0x40 */
    float specularPower;                    /* 0x50 */
    unsigned char lightEnable : 1;          /* 0x54 */
    unsigned char fogEnable : 1;
    unsigned char visible : 1;
};

extern const char D_FE_00128B50[];
extern const char D_FE_00128B58[];
extern const char D_FE_00128B68[];
extern const char D_FE_00128B78[];
extern const char D_FE_00128B90[];
extern const char D_FE_00128BA8[];
extern const char D_FE_00128BB8[];
extern const char D_FE_00128BC0[];
extern const char D_FE_00128BC8[];
extern const char D_FE_00128BD0[];
extern const char D_FE_00128BD8[];
extern const char D_FE_00128BE0[];
extern const char D_FE_00128BE8[];
extern const char D_FE_00128358[];
extern const char D_FE_00128BF0[];
extern const char D_FE_00128BF8[];
extern const char D_FE_00128378[];

extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern double fptodp(float x);

static __inline__ unsigned char GetLightEnable(const AglMaterialBase *self)
{
    return self->lightEnable;
}

static __inline__ unsigned char GetFogEnable(const AglMaterialBase *self)
{
    return self->fogEnable;
}

static __inline__ unsigned char GetVisible(const AglMaterialBase *self)
{
    return self->visible;
}

void Dump__15AglMaterialBasei(AglMaterialBase *self, int indent)
{
    Printf_NoIndent__6ApeLogPCce(D_FE_00128B50);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128B58, self->sortID);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128B68, self->numTexture);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128B78, (int)(self->diffuse.x * 255.0f),
                                 (int)(self->diffuse.y * 255.0f), (int)(self->diffuse.z * 255.0f));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128B90, (int)(self->specular.x * 255.0f),
                                 (int)(self->specular.y * 255.0f), (int)(self->specular.z * 255.0f));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128BA8, fptodp(self->specularPower));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128BB8, GetLightEnable(self) ? D_FE_00128BC0 : D_FE_00128BC8);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128BB8, GetFogEnable(self) ? D_FE_00128BD0 : D_FE_00128BD8);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128BB8, GetVisible(self) ? D_FE_00128BE0 : D_FE_00128BE8);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128358, self->refCount);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128BF0, self->field_24);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128BF8, self->vtbl[3].func((char *)self + self->vtbl[3].delta));
    Printf_NoIndent__6ApeLogPCce(D_FE_00128378);
}
