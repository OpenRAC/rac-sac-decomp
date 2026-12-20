/* CrystalGroundShard_Update__FP4Mobyf -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame step of a crystal ground shard: counts the record's delay down,
 * clears the pending flag, ages the object and destroys it when it runs out or
 * its linked target is gone; while the target allows it, it follows the target's
 * pose, eases the record's value towards its limit and then rescales and damages.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_165558.c.
 */

typedef struct Obj Obj;

typedef struct Link {
    char pad_00[0x40];
    struct Cfg *cfg_40;
    char pad_44[0x20];
    unsigned int flags_64;
} Link;

typedef struct Cfg {
    char pad_00[0x10];
    struct Sub *sub_10;
} Cfg;

typedef struct Sub {
    char pad_00[0x3C];
    unsigned int w_3C;
} Sub;

typedef struct {
    char pad_00[4];
    float f_04;
    float f_08;
    float f_0C;
    int w_10;
    Link *link_14;
    float pose_18[12];
    float pose_48[1];
} Rec;

struct Obj {
    char pad_00[0x58];
    Rec *rec;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float f_70;
};

extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(void *dst, void *a, void *b);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(void *dst, void *src);
extern void CrystalGroundShard_Rescale__FP4Moby(Obj *o);
extern void CrystalGroundShard_Damage__FP4Moby(Obj *o);
extern void MOBY_DestroyMoby__FP4MobybN21(Obj *o, int a, int b, int c);

void CrystalGroundShard_Update__FP4Mobyf(Obj *self, float step)
{
    Rec *rec;
    Link *link;
    int ok;
    float t;
    float lim;
    float u;

    rec = self->rec;
    if (rec->w_10 != 0) {
        rec->w_10 = rec->w_10 - 1;
        return;
    }
    if (self->flags_64 & 0x20) {
        self->flags_64 &= ~0x20;
    }
    self->f_70 = self->f_70 - 1.0f;
    if (self->f_70 < 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    link = rec->link_14;
    ok = 0;
    if (link != 0) {
        if ((link->flags_64 & 0xF) != 1) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }
    if (link != 0) {
        if (link->cfg_40->sub_10->w_3C & 8) {
            MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(self, rec->pose_48, link);
            VEC_CopyMat__FP8MATRIX43PC7MATRIX4(rec->pose_18, rec->link_14);
            ok = 1;
        }
    }
    t = rec->f_04;
    lim = rec->f_0C;
    if (t < lim) {
        u = t + rec->f_08;
        rec->f_04 = u;
        if (lim < u) {
            rec->f_04 = lim;
        }
        ok = 1;
    }
    if (ok) {
        CrystalGroundShard_Rescale__FP4Moby(self);
    }
    CrystalGroundShard_Damage__FP4Moby(self);
}
