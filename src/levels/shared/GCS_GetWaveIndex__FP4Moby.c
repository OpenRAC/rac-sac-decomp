/* GCS_GetWaveIndex__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps an object to its wave index: a type-keyed handler table is tried
 * first, then a search of the 1024 hashed ids. Returns -1 when neither matches.
 */
struct Moby;
struct MobyInfo;

typedef struct {
    int key;
    int pad04;
    int (*fn)(struct Moby *o);
} GcsWaveEntry;

struct MobyInfo {
    char pad00[0x30];
    int type;
};

struct Moby {
    char pad00[0x40];
    struct MobyInfo *info;
    char pad44[0x18];
    int id;
};

extern GcsWaveEntry D_L24_0025AA78[9];
extern const char D_L24_002593A8[];
extern int SIG_ConcatFormatCI__FUiPCce(unsigned int hash, const char *fmt, ...);

int GCS_GetWaveIndex__FP4Moby(struct Moby *o)
{
    int i;
    int type;
    int r;
    int n;
    int want;
    GcsWaveEntry *h;

    if (o == 0)
        return -1;
    type = o->info->type;
    i = 0;
    while (i < 9 && type != D_L24_0025AA78[i].key)
        i++;
    if (i == 9)
        return -1;
    h = &D_L24_0025AA78[i];
    r = h->fn(o);
    if (r >= 0)
        return r + 11;
    want = o->id;
    for (n = 0; n < 0x400; n++) {
        if (want == SIG_ConcatFormatCI__FUiPCce(0xE217458D, D_L24_002593A8, n))
            return n + 11;
    }
    return -1;
}
