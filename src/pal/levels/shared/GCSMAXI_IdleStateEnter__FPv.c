/* GCSMAXI_IdleStateEnter__FPv -- 296 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enter handler of the idle state: sets the three turret timers, blends in the
 * hover motor unless it is already the newest one, and starts the turrets.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10FE58.c.
 */

typedef void (*MotorUpdate)(void *matrix, void *data, float weight);
typedef struct { MotorUpdate tag; char pad[0x58 - 4]; } Ring;
typedef struct { Ring items[3]; unsigned int head; unsigned int count; } Queue;
typedef struct {
    char pad0[0x50];
    float base;
    float aux;
    char pad1[0x5C - 0x58];
    float off[6];
} Sub;
typedef struct {
    char pad[0xC];
    float v[3];
    char pad1[0xFC - 0x18];
    Queue q;
    char pad2[0x244 - 0x20C];
    char blk0[0x30];
    char blk1[0x30];
    char blk2[0x30];
    Sub *sub;
    char pad4[0x408 - 0x2D8];
    int clear;
} Obj;

extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *matrix, void *data, float weight);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(Queue *ring, MotorUpdate tag, float t);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *p, char *q);
extern void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(char *blk, char *src, int n);
extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(char *blk, char *src, float a, float b);

static __inline__ unsigned char LastTagIs(Queue *q, MotorUpdate tag)
{
    if (q->count == 0)
        return 0;
    return q->items[(q->head + q->count - 1) % 3].tag == tag;
}

void GCSMAXI_IdleStateEnter__FPv(Obj *o)
{
    Sub *s;
    int i;
    float base;
    char *p;

    s = o->sub;
    base = s->base;
    for (i = 0; i < 3; i++)
        o->v[i] = base + s->off[i * 3];
    if (!LastTagIs(&o->q, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf)) {
        p = GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&o->q, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f));
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(p, (char *)s + 0x7C);
    }
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(o->blk0, (char *)o->sub + 0x58, 1);
    GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(o->blk1, (char *)o->sub + 0x64, s->base, s->aux);
    GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(o->blk2, (char *)o->sub + 0x70, s->base, s->aux);
    o->clear = 0;
}
