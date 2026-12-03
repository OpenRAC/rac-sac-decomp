/* Forward the operation to the existing handler. */

extern void StartFall__26StaticMidge_FallIntoCombat(int);

void StaticMidge_StartFall__FP4Moby(int argument1)
{
    StartFall__26StaticMidge_FallIntoCombat(*(int *)(argument1 + 0x58) + 0x21c);
}
