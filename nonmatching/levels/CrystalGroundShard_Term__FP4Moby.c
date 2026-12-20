/* CrystalGroundShard_Term__FP4Moby -- 544 bytes. LEVEL3.REL 0x0EAD70 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 12 of 136 words differ.
 * The compiler saves the float register before the general registers in the
 * prologue and orders the local emitter-struct initializers differently
 * (the table address loads, the pointer store and the float moves
 * interleave differently). A scheduling mismatch in the prologue and struct
 * setup.
 *
 * Termination callback for a crystal shard: unlinks its node from the
 * active list, plays a sound and emits three particle bursts along its
 * velocity.
 *
 * Reopen after finding the order of the original emitter struct
 * initialization, for example using a named emitter struct with a brace
 * initializer or a different member order, and compare to the Pokitaru
 * source it was adapted from.
 */
typedef struct Link Link;

struct Link {
    Link *next_00;
    char pad_04[0x10];
    Link *prev_14;
};

typedef struct {
    char pad_00[0x78];
    Link link_78;
} Node;

typedef struct {
    char pad_00[0x10];
    float v_10[3];
    char pad_1C[0x14];
    float p_30[3];
    char pad_3C[0x1C];
    Node *node_58;
} Obj;

typedef struct {
    int a;
    int b;
    int c;
    char *p;
    int w;
    float one;
    float t;
    char *q;
} Init;

extern float D_L03_00295430;
extern char D_L03_002D6D80[];
extern char D_L03_002D6DB8[];
extern char D_L03_003DA630[];

extern void MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Obj *o, void *handle, float a, float b, int c, float d, unsigned char e, unsigned char f);
extern void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int count, float *pos, int c, float f0, float f1);

static __inline__ void Mad3(float *r, float *p, float *v, float k)
{
    r[0] = p[0] + v[0] * k;
    r[1] = p[1] + v[1] * k;
    r[2] = p[2] + v[2] * k;
}

void CrystalGroundShard_Term__FP4Moby(Obj *o)
{
    Link *l;
    struct {
        float pos[3];
        Init init;
    } loc;

    l = &o->node_58->link_78;
    if (l->prev_14 != 0) {
        l->prev_14->next_00 = l->next_00;
        if (l->next_00 != 0)
            l->next_00->prev_14 = l->prev_14;
        l->prev_14 = 0;
    }
    loc.init.t = o->p_30[1];
    loc.init.q = D_L03_002D6D80;
    loc.init.one = 1.0f;
    loc.init.q = D_L03_002D6D80;
    loc.init.t = o->p_30[1];
    loc.init.one = 1.0f;
    loc.init.p = D_L03_002D6DB8;
    loc.init.w = 0;
    loc.init.a = 0;
    loc.init.b = 0;
    loc.init.c = 0;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(o, D_L03_003DA630, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    Mad3(loc.pos, o->p_30, o->v_10, 0.16500000655651093f);
    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff((int)D_L03_00295430, loc.pos, 1, 0.0f, 0.0f);
    Mad3(loc.pos, o->p_30, o->v_10, 0.33000001311302185f);
    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff((int)D_L03_00295430, loc.pos, 1, 0.0f, 0.0f);
    Mad3(loc.pos, o->p_30, o->v_10, 0.550000011920929f);
    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff((int)D_L03_00295430, loc.pos, 1, 0.0f, 0.0f);
}
