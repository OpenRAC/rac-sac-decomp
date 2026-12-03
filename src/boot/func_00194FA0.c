/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/sceSifRemoveRpc.c
 */

/* func_00194FA0 0x01ED4958 -- unlinks a server record from a queue's singly linked list with interrupts disabled; returns the predecessor (or the queue head). */
typedef struct SifServer {
    char pad0[0x38];
    struct SifServer *link;
} SifServer;

typedef struct {
    char pad0[8];
    SifServer *head;
} SifQueue;

extern int func_0019A4F0(void);
extern int func_0019A540(void);

SifServer *func_00194FA0(SifServer *sd, SifQueue *qd) {
    SifServer *s;

    func_0019A4F0();
    s = qd->head;
    if (s == sd) {
        qd->head = s->link;
    } else {
        while (s != 0) {
            if (s->link == sd) {
                s->link = sd->link;
                break;
            }
            s = s->link;
        }
    }
    func_0019A540();
    return s;
}
