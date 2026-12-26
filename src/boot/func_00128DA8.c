/* func_00128DA8 -- 1240 bytes.
 *
 * Copies the data of one frame to the destination and returns the number of
 * bytes. When the wanted offset lies in the buffered part it skips forward,
 * otherwise it cancels the reads and empties the ring. Without a ring it
 * reads directly and waits. With a ring it takes the bytes from the buffer,
 * across its end if needed, and keeps background reads going until enough
 * data arrived or a read failed.
 *
 * Reconstructed form: five checks of the figures, each an if with an empty
 * body. They look at the skipped part, at
 * the bytes of the direct read, at the total, at the time after the read and at
 * the part of the file that is left, with the limit made from it. The compiler
 * removes all five, so the retail code has no instruction for them. It shows
 * them in the registers: the skipped bytes, the bytes read, the time and the
 * rest of the file are each in $a1, as values that are still needed in a later
 * part. The time is copied there first; the rest of the file is worked out
 * there and copied on to $a0, the register of the limit. Without the checks
 * they stay in $v0, $v1 or $a0, and the function is 16 bytes shorter.
 *
 * In SimulateRate, ticks holds the time that the bytes should take first and then
 * the clock: the retail code has both in $s1, and no form with a variable for each
 * value matches.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/func_01EB10E8.c (GPL-3.0).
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

extern int func_00126098(int file);
extern int sceDisplayGetVcount__Fv(void);
extern int func_00126A70(ReadRequest *request);
extern unsigned int func_00126F68(void);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern unsigned int func_00128670(unsigned int multiplier, unsigned int value, unsigned int divisor);
extern void func_001270B0(void *target, const void *source, unsigned int bytes);
extern void func_00128A70(ReadRequest *request);

static __inline__ void SimulateRate(BinkIo *io, unsigned int bytes, unsigned int started)
{
    unsigned int ticks = func_00128670(bytes, 1000, io->simulated_rate);
    unsigned int now = func_00126F68();

    io->delay += ticks - (now - started);
    while (io->delay > 0) {
        do {
            ticks = func_00126F68();
        } while ((int)(ticks - now) < io->delay);
        io->delay -= ticks - now;
        now = ticks;
    }
}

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

static __inline__ void StartRead(BinkIo *io)
{
    int size;

    if (sceDisplayGetVcount__Fv()) {
        io->failed = 1;
        return;
    }
    if (io->reading)
        return;
    size = io->file_size - (io->file_position + io->file_start);
    if (io->space >= 4096 && size > 0) {
        io->read_while_working = io->working;
        io->read_started = func_00126F68();
        io->reading = 1;
        if (size > 4096)
            size = 4096;
        io->request.offset = io->file_position + io->file_start;
        io->request.size = size;
        io->request.destination = io->fill_at;
        io->request.reader = io;
        io->request.complete = func_00128A70;
        if (!func_00126A70(&io->request)) {
            io->failed = 1;
            io->reading = 0;
        }
    } else {
        io->capacity = io->available;
    }
}

int func_00128DA8(BinkIo *io, unsigned int frame, int offset, void *destination, unsigned int size)
{
    unsigned int total = 0;
    unsigned int entered;
    unsigned int rest;
    unsigned int limit;
    int enabled;

    if (io->failed)
        return 0;
    entered = func_00126F68();
    if (offset != -1 && io->position != offset) {
        if (offset > io->position && offset <= io->file_position) {
            unsigned int skip;

            enabled = func_0019A4F0();
            skip = offset - io->position;
            io->position = offset;
            io->space += skip;
            io->available -= skip;
            io->read_at += skip;
            if (io->read_at > io->end)
                io->read_at -= io->buffer_size;
            if ((skip > io->file_size || io->read_at < io->start) && io->position > io->file_size) { }
            if (enabled)
                func_0019A540();
        } else {
            io->request.complete = 0;
            func_00126098(io->request.file);
            io->reading = 0;
            enabled = func_0019A4F0();
            io->file_position = offset;
            io->position = offset;
            io->space = io->buffer_size;
            io->available = 0;
            io->read_at = io->start;
            io->fill_at = io->start;
            if (enabled)
                func_0019A540();
        }
    }
    if (io->start == 0) {
        unsigned int started = func_00126F68();
        unsigned int count = ReadNow(io, io->file_position, destination, size);
        unsigned int now;

        if (count < size)
            io->failed = 1;
        io->file_position += count;
        io->position += count;
        io->bytes_read += count;
        total = count;
        if ((count > io->simulated_rate || count > size) && io->position > io->file_size) { }
        if (io->simulated_rate)
            SimulateRate(io, total, started);
        now = func_00126F68();
        io->total_time += now - started;
        io->foreground_time += now - entered;
        if ((total > size || total > io->file_size) && io->simulated_rate == 0) { }
        if ((now == 0 || now - started > now - entered) && now < started) { }
    } else {
        while (size && !io->failed) {
            unsigned int count;

            StartRead(io);
            count = io->available;
            if (count) {
                unsigned int part;

                if (count > size)
                    count = size;
                io->position += count;
                size -= count;
                total += count;
                part = io->end - io->read_at;
                if (count >= part) {
                    func_001270B0(destination, io->read_at, part);
                    destination = (unsigned char *)destination + part;
                    count -= part;
                    io->read_at = io->start;
                    enabled = func_0019A4F0();
                    io->available -= part;
                    io->space += part;
                    if (enabled)
                        func_0019A540();
                }
                if (count) {
                    func_001270B0(destination, io->read_at, count);
                    destination = (unsigned char *)destination + count;
                    io->read_at += count;
                    enabled = func_0019A4F0();
                    io->available -= count;
                    io->space += count;
                    if (enabled)
                        func_0019A540();
                }
            }
        }
        io->foreground_time += func_00126F68() - entered;
    }
    rest = io->file_size - io->position;
    if (rest < io->buffer_size)
        limit = rest;
    else
        limit = io->buffer_size;
    io->capacity = limit;
    if (io->available + 4096 > io->capacity)
        io->capacity = io->available;
    if ((limit > rest || rest > io->file_size) && io->fill_at > io->end) { }
    return total;
}
