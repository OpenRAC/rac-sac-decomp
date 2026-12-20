/* CrateShared_Fall__FP4MobyPf -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a falling crate's motion state and reports the distance moved.
 *
 * Adapted from rac5-sm src/levels/03_kalidon/LEVEL_03_1DB8E8.c.
 */

struct State {
    int result;
    float vel;
    float limit;
    float pos;
};

struct Moby {
    char pad0[0x34];
    float dist;             /* 0x34 */
    char pad38[0xD];
    unsigned char mode;     /* 0x45 */
    unsigned char kind;     /* 0x46 */
    char pad47[0xD];
    struct State *state;    /* 0x54 */
};

extern void func_L01_117FF0(struct Moby *o);
extern int CrateShared_FindCrateDirectlyBelow__FP4Moby(struct Moby *o);
extern void CrateShared_ResetFall__FP4Moby(struct Moby *o);

void CrateShared_Fall__FP4MobyPf(struct Moby *o, float *out)
{
    struct State *s = o->state;
    float prev;

    if (out)
        *out = 0;
    if (s->limit == 0.0f) {
        func_L01_117FF0(o);
        return;
    }
    prev = o->dist;
    s->pos -= s->vel;
    o->dist += s->vel;
    s->vel += -0.02000000142f;
    if (s->pos >= s->limit) {
        o->dist += s->pos - s->limit;
        if (o->kind == 1) {
            s->result = CrateShared_FindCrateDirectlyBelow__FP4Moby(o);
            if (s->result)
                o->mode = 1;
            else
                o->mode = 3;
        } else {
            o->mode = 1;
        }
        CrateShared_ResetFall__FP4Moby(o);
    }
    if (out)
        *out = o->dist - prev;
}
