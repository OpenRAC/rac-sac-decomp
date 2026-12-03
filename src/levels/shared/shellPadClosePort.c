/* Forward the operation to the existing handler. */

extern unsigned int scePadPortClose(int, int);

void shellPadClosePort(int argument1)
{
    scePadPortClose(*(int *)(argument1 + 0x118), *(int *)(argument1 + 0x11c));
}
