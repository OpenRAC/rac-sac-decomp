/* func_00129478 -- 248 bytes.
 *
 * Reads the header part of a Bink movie and waits for it. Moves the file
 * position to the given offset unless it is -1, reads the bytes into the
 * destination, marks the reader as failed when fewer bytes arrive, advances
 * the positions and limits the capacity to the rest of the file or the ring
 * size. Returns the number of bytes read.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/func_01EB17B8.c (GPL-3.0).
 */

/* The completion handler runs at interrupt time and updates the state and
 * the counters of this record while the player reads them, so these fields
 * are volatile.
 */
typedef struct BinkIo BinkIo;
typedef struct ReadRequest ReadRequest;

struct ReadRequest {
    volatile int state;
    volatile int result;
    int offset;
    unsigned int size;
    void *destination;
    BinkIo *reader;
    int file;
    void (*complete)(ReadRequest *request);
    ReadRequest *volatile previous;
    ReadRequest *volatile next;
};

struct BinkIo {
    unsigned char callbacks[0x20];
    volatile unsigned int failed;
    volatile unsigned int reading;
    volatile unsigned int bytes_read;
    volatile unsigned int working;
    volatile unsigned int total_time;
    volatile unsigned int foreground_time;
    volatile unsigned int idle_time;
    volatile unsigned int working_time;
    volatile unsigned int buffer_size;
    volatile unsigned int peak;
    volatile unsigned int capacity;
    volatile unsigned int available;
    volatile unsigned int suspended;
    volatile unsigned int file_position;
    unsigned int position;
    unsigned char *read_at;
    volatile unsigned int space;
    unsigned char *start;
    unsigned char *end;
    unsigned char *fill_at;
    unsigned int file_start;
    unsigned int file_size;
    unsigned int simulated_rate;
    int delay;
    unsigned int read_while_working;
    unsigned int read_started;
    ReadRequest request;
    unsigned char fieldsB0[0x94];
};

extern int func_00126A70(ReadRequest *request);

static __inline__ unsigned int ReadNow(BinkIo *io, int offset, void *destination, unsigned int size)
{
    ReadRequest *request = &io->request;

    request->offset = offset;
    request->size = size;
    request->destination = destination;
    request->complete = 0;
    if (func_00126A70(request)) {
        while (request->state < 3)
            ;
        if (request->state == 5)
            return request->result;
    }
    return 0;
}

int func_00129478(BinkIo *io, int offset, void *destination, unsigned int size)
{
    unsigned int bytes;

    if (offset != -1 && io->file_position != offset)
        io->file_position = offset;
    bytes = ReadNow(io, io->file_position + io->file_start, destination, size);
    if (bytes != size)
        io->failed = 1;
    io->file_position += bytes;
    io->position = io->file_position;
    io->capacity = io->file_size - io->position < io->buffer_size ? io->file_size - io->position : io->buffer_size;
    return bytes;
}
