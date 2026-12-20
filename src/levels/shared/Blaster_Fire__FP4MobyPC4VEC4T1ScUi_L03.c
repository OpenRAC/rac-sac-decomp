/* Blaster_Fire__FP4MobyPC4VEC4T1ScUi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For a blaster whose config carries the expected tag, creates a shot for
 * each of the n elements and reports whether any shot was created; when one
 * was, notifies the owner that the blaster has fired.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_148060.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct {
    char pad00[0x30];
    unsigned int tag;
} Cfg;

struct Moby {
    char pad00[0x40];
    Cfg *cfg;
};

typedef struct {
    char pad00[0x5C];
    unsigned int w5C;
} Info;

extern Info *GADGET_GetData__FUi(unsigned int id);
extern int Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(Moby *o, const VEC4 *elem, VEC4 *out, unsigned int w);
extern void Blaster_HasFired__FP4MobyScSc(Moby *o, signed char kind, signed char n);

int Blaster_Fire__FP4MobyPC4VEC4T1ScUi(Moby *o, const VEC4 *elems, VEC4 *out, signed char kind, unsigned int n)
{
    int found;
    unsigned int i;
    Info *info;

    if (o->cfg->tag != 0xE997AD78) {
        return 0;
    }
    found = 0;
    info = GADGET_GetData__FUi(2);
    for (i = 0; i < n; i++) {
        if (Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(o, elems + i, out + kind, info->w5C) != 0) {
            found = 1;
        }
    }
    if (found) {
        Blaster_HasFired__FP4MobyScSc(o, kind, (signed char)n);
    }
    return found;
}
