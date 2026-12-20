/* func_L03_135450 -- 324 bytes. LEVEL3.REL 0x135450 (5 placements).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x18; 2 of 81 words differ.
 * Only the prologue order differs: retail copies the second argument into a
 * saved register before storing the return address, while the attempt
 * stores the return address first. Mismatch class: instruction scheduling.
 *
 * Resets an object's five-float tracks from its current track, asks a
 * helper for a new target position and, when one is found, latches it with
 * zero velocity and sets a found flag.
 *
 * Reopen with the second argument consumed earlier in the function (for
 * example its key read into a local before the track-copy loops) so the
 * compiler schedules the argument copy ahead of the return-address save.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Target {
    Vec3 pos;
    float vel[3];
} Target;

typedef struct Obj {
    char pad_000[0xD70];
    float cur[5];          /* 0xD70 */
    float t1[5];           /* 0xD84 */
    float t2[5];           /* 0xD98 */
    float t3[5];           /* 0xDAC */
    float t4[5];           /* 0xDC0 */
    Target tgt;            /* 0xDD4 */
    Vec3 cand;             /* 0xDEC */
    unsigned char found;   /* 0xDF8 */
} Obj;

typedef struct Args {
    char pad_00[0x10];
    int key;
} Args;

extern void func_L03_1353A8(float *track);
extern int func_L03_135270(Vec3 *cand, int a, int key, float x, float y, float z);

void func_L03_135450(Obj *self, Args *a)
{
    int i;
    int j;
    int k;
    int m;
    float *p;
    Target *t;

    p = self->cur;
    func_L03_1353A8(p);
    for (i = 0; i < 5; i++) {
        self->t4[i] = p[i];
    }
    for (j = 0; j < 5; j++) {
        self->t2[j] = self->cur[j];
    }
    for (k = 0; k < 5; k++) {
        self->t1[k] = self->cur[k];
    }
    for (m = 0; m < 5; m++) {
        self->t3[m] = 0.0f;
    }
    if (func_L03_135270(&self->cand, 0, a->key, self->cur[0], 0.0f, 0.0f)) {
        t = &self->tgt;
        self->tgt.pos = self->cand;
        t->vel[2] = 0.0f;
        t->vel[1] = 0.0f;
        t->vel[0] = 0.0f;
        self->found = 1;
    } else {
        self->found = 0;
    }
}
