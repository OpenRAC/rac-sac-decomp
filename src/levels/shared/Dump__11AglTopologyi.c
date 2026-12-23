/* Dump__11AglTopologyi -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the topology's mesh count, reference count, hashes and bounding sphere,
 * then its sub-meshes when the level is above one.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    u32 type : 6;                   /* 0x02 */
    u32 id : 22;                    /* 0x04 */
    u32 flags : 4;
    void *tag;                      /* 0x08 */
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct AglSubMesh AglSubMesh;
typedef struct AglMaterial AglMaterial;

typedef struct AglTopologySlot {
    AglSubMesh *mesh;               /* 0x00 */
    AglMaterial *material;          /* 0x04 */
} AglTopologySlot;

typedef struct Sphere {
    float x, y, z;                  /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct AglTopology {
    ApeBaseObj base;                /* 0x000 */
    AglTopologySlot slots[32];      /* 0x010 */
    unsigned short slotCount;       /* 0x110 */
    unsigned char castsShadow : 1;  /* 0x112 */
    unsigned char discShadow : 1;
    unsigned char drawWithShadow : 1;
    unsigned char flag3 : 1;
    char pad_113[0xD];
    Sphere sphere;                  /* 0x120 */
    u32 nameHash;                   /* 0x130 */
    float shadowLength;             /* 0x134 */
    void *shadowCaster;             /* 0x138 */
    u32 field13C;                   /* 0x13C */
} __attribute__((aligned(16))) AglTopology;

extern const char D_FE_001291E0[];
extern const char D_FE_001291E8[];
extern const char D_FE_001291F8[];
extern const char D_FE_00128368[];
extern const char D_FE_00129208[];
extern const char D_FE_00128378[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern void Dump__14AglSubMeshBasei(AglSubMesh *self, int level);

void Dump__11AglTopologyi(AglTopology *self, int level)
{
    const Sphere *sphere = &self->sphere;
    u32 i;

    Printf__6ApeLogPCce(D_FE_001291E0);
    Printf_NoIndent__6ApeLogPCce(D_FE_001291E8, self->slotCount);
    Printf_NoIndent__6ApeLogPCce(D_FE_001291F8, self->base.refCount);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128368, self->nameHash, self->field13C);
    Printf_NoIndent__6ApeLogPCce(D_FE_00129208, self->sphere.x, self->sphere.y, self->sphere.z, sphere->radius);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128378);
    if (level > 1) {
        for (i = 0; i < self->slotCount; i++) {
            Dump__14AglSubMeshBasei(self->slots[i].mesh, level - 1);
        }
    }
}
