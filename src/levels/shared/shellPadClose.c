/* Run the existing handlers in their original order. */

extern int scePadEnd(void);
extern unsigned int scePadPortClose(int, int);

void shellPadClose(void)
{
    scePadPortClose(0,0);
    scePadEnd();
}
