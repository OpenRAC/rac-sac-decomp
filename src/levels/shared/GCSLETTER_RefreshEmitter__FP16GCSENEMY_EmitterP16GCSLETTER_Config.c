/* GCSLETTER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLETTER_Config -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the letter emitter's flee-state configuration, then refreshes
 * every troupe record in the shared troupe table against the troupe config.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSLANCER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLANCER_Config.c
 * (the troupe-table refresh loop).
 */

typedef struct {
    char pad_00[0x8];
    float f8;
    char pad_0C[0x100];
    float f10C;
} Cfg;

typedef struct {
    char pad_00[0x18];
    char *first_18;
    int count_1C;
} Table;

extern Table D_L24_003A484C;
extern char D_L24_0025B7D8[];

extern void GCSLETTER_FleeRefreshConfig__FP25GCSLETTER_FleeStateConfig(char *cfg);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(char *troupe, char *cfg);

void GCSLETTER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLETTER_Config(char *emitter, Cfg *cfg)
{
    char *p;
    char *end;
    char *troupe;

    GCSLETTER_FleeRefreshConfig__FP25GCSLETTER_FleeStateConfig((char *)cfg + 0x18);
    p = D_L24_003A484C.first_18;
    end = p + D_L24_003A484C.count_1C * 0x68;
    troupe = D_L24_0025B7D8;
    while (p != end) {
        GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(p, troupe);
        p += 0x68;
    }
}
