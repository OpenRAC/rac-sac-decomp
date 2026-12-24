/* func_001747C0 -- 296 bytes.
 *
 * A function of the boot executable at 0x001747C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a block of memory to the I/O processor by DMA, and waits for the end of
 * the transfer when the last argument is set. Returns 0, 37 when an address or the
 * length is not a multiple of 16, after an error message for each of them, or 13
 * when the transfer could not be started. The original tests the three values
 * together first, then each one again for its message.
 */

typedef struct Transfer {
    void *source;
    void *destination;
    int length;
    int mode;
} Transfer;

extern const char D_002033E0[]; /* "FMOD_Command_SendToIOP ... (*src %p* dest %p len %08X)\n" */
extern const char D_00203450[]; /* "FMOD_Command_SendToIOP ... (src %p *dest %p* len %08X)\n" */
extern const char D_002034C0[]; /* "FMOD_Command_SendToIOP ... (src %p dest %p *len %08X*)\n" */
extern const char D_00203530[]; /* "FMOD_Command_SendToIOP : ERROR - DMA failed ..." */
extern int func_00186368(const char *format, ...);
extern int func_00191100(int transfer);
extern int func_00193A50(Transfer *transfer, int count);

int func_001747C0(void *destination, void *source, int length, int wait)
{
    Transfer transfer;
    int id;

    if (((int)source & 15) || ((int)destination & 15) || (length & 15)) {
        if ((int)source & 15) {
            func_00186368(D_002033E0, source, destination, length);
        }
        if ((int)destination & 15) {
            func_00186368(D_00203450, source, destination, length);
        }
        if (length & 15) {
            func_00186368(D_002034C0, source, destination, length);
        }
        return 37;
    }
    transfer.source = source;
    transfer.destination = destination;
    transfer.length = length;
    transfer.mode = 0;
    id = func_00193A50(&transfer, 1);
    if (!id) {
        func_00186368(D_00203530, source, destination, length);
        return 13;
    }
    if (wait) {
        while (func_00191100(id) >= 0) {
        }
    }
    return 0;
}
