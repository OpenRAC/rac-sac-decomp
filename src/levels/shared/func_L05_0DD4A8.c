/* func_L05_0DD4A8 -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages and spins every particle of a list of emitters; a particle whose life
 * is over is replaced by the last one of its emitter.
 */

typedef struct Particle {
    char pad_00[0x20];
    float life;             /* 0x20 */
    float lifeStep;         /* 0x24 */
    int unk_28;
    float dirSin;           /* 0x2C */
    float dirCos;           /* 0x30 */
    float spinSin;          /* 0x34 */
    float spinCos;          /* 0x38 */
} Particle;

typedef struct Emitter {
    struct Emitter *next;   /* 0x00 */
    char pad_04[0x8];
    Particle *particles;    /* 0x0C */
    int count;              /* 0x10 */
} Emitter;

typedef struct EmitterList {
    char pad_00[0x8];
    Emitter *head;          /* 0x08 */
} EmitterList;

void func_L05_0DD4A8(EmitterList *self)
{
    Emitter *emitter;
    Particle *p;
    Particle *end;
    float s;
    float c;
    float spinSin;
    float spinCos;

    for (emitter = self->head; emitter != 0; emitter = emitter->next) {
        p = emitter->particles;
        end = p + emitter->count;
        do {
            s = p->dirSin;
            c = p->dirCos;
            spinSin = p->spinSin;
            spinCos = p->spinCos;
            p->life += p->lifeStep;
            p->dirSin = spinCos * s - spinSin * c;
            p->dirCos = spinCos * c + spinSin * s;
            if (p->life >= 1.0f) {
                end--;
                *p = *end;
            } else {
                p++;
            }
        } while (p != end);
        emitter->count = end - emitter->particles;
    }
}
