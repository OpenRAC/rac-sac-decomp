/* __sjpopnthrow -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the current handler under setjmp/longjmp exception handling: runs its
 * pending cleanups, pops it off the handler chain and throws again.
 */

/* libgcc _eh.o: __sjpopnthrow, adapted from the public GNU libgcc2.c
 * (GPL-2.0-or-later with the libgcc linking exception). */

struct eh_context
{
  void *handler_label;
  void **dynamic_handler_chain;
  void *info;
  void *table_index;
};

extern struct eh_context *(*D_FE_0010C624)(void);

extern void __terminate(void);
extern void __sjthrow(void) __attribute__((noreturn));

void __sjpopnthrow(void)
{
  struct eh_context *eh = (*D_FE_0010C624) ();
  void ***dhc = &eh->dynamic_handler_chain;
  void (*func)(void *, int);
  void *arg;
  void ***cleanup;

  /* The cleanup chain is one word into the buffer.  Get the cleanup chain.  */
  cleanup = (void ***)&(*dhc)[1];

  /* If there are any cleanups in the chain, run them now.  */
  if (cleanup[0])
    {
      double store[200];
      void **buf = (void **)store;
      buf[1] = 0;
      buf[0] = (*dhc);

      /* try { */
      if (! __builtin_setjmp (&buf[2]))
	{
	  *dhc = buf;

	  while (cleanup[0])
	    {
	      func = (void (*)(void *, int))cleanup[0][1];
	      arg = (void *)cleanup[0][2];

	      /* Update this before running the cleanup.  */
	      cleanup[0] = (void **)cleanup[0][0];

	      (*func) (arg, 2);
	    }
	  *dhc = buf[0];
	}
      /* catch (...) */
      else
	{
	  __terminate ();
	}
    }

  /* Then we pop the top element off the dynamic handler chain.  */
  *dhc = (void **)(*dhc)[0];

  __sjthrow ();
}
