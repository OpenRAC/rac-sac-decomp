/* Dump__11ApeLightDefi -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a light definition to the log: its type by name, colour, intensity and
 * attenuation, after the part common to all definitions.
 */

typedef struct ApeLightDef {
    char pad_00[0x70];
    int type;                               /* 0x70 */
    char pad_74[0x0C];
    float colour[4];                        /* 0x80 */
    float intensity;                        /* 0x90 */
    float atten[3];                         /* 0x94 */
} ApeLightDef;

/* The printable name of each light type. */
typedef struct LightTypeNames {
    const char *name[4];
} LightTypeNames;

extern const LightTypeNames D_FE_00134778;
extern const char D_FE_00134788[];
extern const char D_FE_00134798[];
extern const char D_FE_001347A0[];
extern const char D_FE_001347B0[];
extern const char D_FE_001347C0[];
extern const char D_FE_001347D0[];

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);
extern void Dump__11ApeIDefBasei(ApeLightDef *self, int detail);

void Dump__11ApeLightDefi(ApeLightDef *self, int detail)
{
    LightTypeNames types = D_FE_00134778;

    Printf__6ApeLogPCce(D_FE_00134788);
    Dump__11ApeIDefBasei(self, detail);
    Printf_NoIndent__6ApeLogPCce(D_FE_00134798, types.name[self->type]);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347A0, self->colour[0], self->colour[1], self->colour[2]);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347B0, self->intensity);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347C0, self->atten[0], self->atten[1], self->atten[2]);
    Printf_NoIndent__6ApeLogPCce(D_FE_001347D0);
}
