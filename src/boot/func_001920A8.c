/* func_001920A8 -- 468 bytes.
 *
 * A function of the boot executable at 0x001920A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes one byte out of the receive ring of the debug terminal. The second
 * function handles the events of the terminal connection: received data is
 * collected and a complete packet goes into the ring, outgoing data is sent
 * when the host can take it, and the end of the transfer clears the busy flag.
 *
 * The connection calls the handler outside the threads that write and wait,
 * so the lengths and the busy flag that both sides use are volatile.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED1D40.c and
 * src/boot/func_01ED1D80.c.
 */

struct TtyRing {
    int capacity;
    unsigned int count;
    unsigned char *read_position;
    unsigned char *write_position;
    unsigned char bytes[0x100];
};

struct TtyState {
    int socket;
    volatile int send_length;       /* 0x04 */
    volatile int receive_length;    /* 0x08 */
    volatile int busy;              /* 0x0C */
    unsigned char *send_position;   /* 0x10 */
    unsigned char *receive_buffer;  /* 0x14 */
    struct TtyRing *ring;           /* 0x18 */
};

extern int func_0019C8A0(int socket, void *buffer, int length);
extern int func_0019C8D8(int socket, void *buffer, unsigned short length);
extern void func_00192068(struct TtyRing *ring);
extern void func_00193890(const char *format, ...);

extern const char D_00205588[]; /* "TTY: packet size larger than expect\n" */
extern const char D_002055B0[]; /* "TTY: receive error" */
extern const char D_002055C8[]; /* "TTY: send err %d\n" */
extern const char D_002055E0[]; /* "TTY: err ti->wlen=%08x\n" */

void func_001920A8(struct TtyRing *ring)
{
    --ring->count;
    ++ring->read_position;
    if (ring->read_position == ring->bytes + ring->capacity)
        ring->read_position = ring->bytes;
}

void func_001920E8(int event, int count, struct TtyState *state)
{
    unsigned char *packet;
    int sent;

    switch (event) {
    case 1:
    case 2:
        if (count != 0) {
            int offset;

            if ((unsigned int)(state->receive_length + count) > 0x140)
                func_00193890(D_00205588);
            offset = state->receive_length;
            count = func_0019C8A0(state->socket, state->receive_buffer + offset, (unsigned short)count);
            if (count < 0)
                func_00193890(D_002055B0);
            state->receive_length += count;
        } else {
            packet = state->receive_buffer;
            for (count = 12; count < *(unsigned short *)packet; count++) {
                *state->ring->write_position = state->receive_buffer[count];
                func_00192068(state->ring);
            }
            state->receive_length = 0;
        }
        break;
    case 3:
        sent = func_0019C8D8(state->socket, state->send_position, state->send_length);
        if (sent < 0) {
            func_00193890(D_002055C8, sent);
            state->busy = 0;
        } else {
            state->send_position += sent;
            state->send_length -= sent;
        }
        break;
    case 4:
        if (state->send_length != 0)
            func_00193890(D_002055E0, state->send_length);
        state->busy = 0;
        break;
    }
}
