/* Dump__10ApeGeomDefi -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a geometry definition to the log, and its levels of detail when the
 * requested depth goes further than the definition itself.
 */

typedef struct AglTopology AglTopology;
typedef struct ApeLog ApeLog;

/* One level of detail. */
typedef struct GeomLod {
    AglTopology *topology;                  /* 0x00 */
    float distance;                         /* 0x04 */
} GeomLod;

typedef struct ApeGeomDef {
    char pad_00[0x70];
    unsigned char lodCount;                 /* 0x70 */
    char pad_71[0xB];
    GeomLod lods[4];                        /* 0x7C */
} ApeGeomDef;

extern const char D_FE_001344F8[];
extern const char D_FE_00134508[];
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeIDefBasei(ApeGeomDef *self, int depth);
extern void Dump__11AglTopologyi(AglTopology *self, int depth);

void Dump__10ApeGeomDefi(ApeGeomDef *self, int depth)
{
    unsigned int i;

    Printf__6ApeLogPCce(D_FE_001344F8);
    Dump__11ApeIDefBasei(self, depth);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134508, self->lodCount);
    if (depth >= 2) {
        for (i = 0; i < self->lodCount; i++) {
            Dump__11AglTopologyi(self->lods[i].topology, depth - 1);
        }
    }
}
