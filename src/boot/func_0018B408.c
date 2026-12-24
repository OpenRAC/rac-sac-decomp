/* func_0018B408 -- 432 bytes.
 *
 * A function of the boot executable at 0x0018B408; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the digits of a number to a buffer with a comma between groups of
 * three digits left of the decimal point, stores the new length and returns
 * the buffer. A number with an exponent is returned unchanged. The state of
 * the scan and the place of the point stay in memory, as in the retail code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/add_separators.c.
 */
extern void *func_00184704(void *, const void *, unsigned int);
extern void *alloca(unsigned int);

char *func_0018B408(char *buf, char *start, char *end, int *len) {
    int n = end - start + 10;
    char *q = alloca(n) + n - 1;
    struct { int state; char *dot; } s;
    char *p;
    int count = 0;

    if (!buf)
        return 0;
    if (!start)
        return 0;
    if (!end)
        return 0;

    p = start;
    s.state = 0;
    s.dot = end;
    for (; p <= end && s.state != 2; p++) {
        switch (*p) {
        case '.':
            s.dot = p;
            if (!s.state)
                s.state = 1;
            break;
        case 'E':
        case 'e':
            s.state = 2;
            break;
        }
    }

    if (s.state == 2)
        return start;

    for (p = end; start < p; p--) {
        *q-- = *p;
        if (!(s.dot < p)) {
            if (count % 3 == 0 && count != 0) {
                *q-- = ',';
                n++;
            }
            count++;
        }
    }

    *q = *p;
    n -= 10;
    func_00184704(buf, q, n);
    *len = n;
    return buf;
}
