/* GCSHIP_JetRefreshConfig__Fv -- 156 bytes. LEVEL24.REL:0x0FB7E0 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * unresolved external symbol(s): D_L24_0025C918, D_L24_003A5E20 retail data
 * targets in this body: 0x35DE68, 0x3A5E20, 0x25C918 add a SRC.map, or name
 * the symbol func_/D_<offset>.
 *
 * Ported from src/levels/15_giant_clank_metalis/LEVEL_15_1359B8.c; the two
 * bodies are identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

typedef struct {
    char pad00[0x24];
    int w24;
    int w28;
    int w2C;
    char pad30[0xC8 - 0x30];
} Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int id;
    float x;
    float y;
    Vec3 v;
} Place;

extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(char *p);
extern void VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(Obj *p, float x, float y);
extern void MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(void *self, Obj *m, float x, float y, float z);
extern char D_L24_0035DE68[];
extern Obj D_L24_003A5E20[];
extern Place D_L24_0025C918[];

void GCSHIP_JetRefreshConfig__Fv(void)
{
    int i;
    Obj *o;
    Vec3 *v;

    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L24_0035DE68);
    for (i = 0; i < 2; i++) {
        o = &D_L24_003A5E20[i];
        VEC_MakeMat3FromYawPitch__FP7MATRIX3ff(o, D_L24_0025C918[i].x, D_L24_0025C918[i].y);
        v = &D_L24_0025C918[i].v;
        o->w24 = 0;
        o->w28 = 0;
        o->w2C = 0;
        MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(0, o, v->x, v->y, v->z);
    }
}
