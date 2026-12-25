/* func_00116828 -- 816 bytes.
 *
 * A function of the boot executable at 0x00116828; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Walks up the stack from a throw until a frame has a matching handler,
 * remembering the first cleanup on the way. Ends the program when nothing
 * handles the exception. Then unwinds again to that frame, copies the saved
 * registers into the caller's save area and returns the handler.
 *
 * The last test, on the saved state of the return address column, has no
 * effect: it only matters on machines with register windows, so the retail
 * code loads the state and does nothing with it. The test for register windows
 * in the copy loop is kept from the published source; it is always false here.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_1E97900.c.
 */

/* Follows throw_helper of libgcc2.c in the public GCC runtime source
 * (GPL-2.0-or-later with the linking exception below). */

/* More subroutines needed by GCC output code on some machines.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

#define FIRST_PSEUDO_REGISTER 79

typedef struct frame_state
{
  void *cfa;
  void *eh_ptr;
  long cfa_offset;
  long args_size;
  long reg_or_offset[FIRST_PSEUDO_REGISTER+1];
  unsigned short cfa_reg;
  unsigned short retaddr_column;
  char saved[FIRST_PSEUDO_REGISTER+1];
} frame_state;

struct eh_context
{
  void *handler_label;
  void **dynamic_handler_chain;
  void *info;
  void *table_index;
};

typedef struct exception_descriptor
{
  void *runtime_id_field;
} exception_descriptor;

typedef struct old_exception_table
{
  void *start_region;
  void *end_region;
  void *exception_handler;
} old_exception_table;

typedef struct __eh_info __eh_info;

typedef int word_type __attribute__ ((mode (__word__)));
typedef int ptr_type __attribute__ ((mode (pointer)));

#define NEW_EH_RUNTIME ((void *) -2)

#define REG_SAVED_REG 2

extern void func_00115FC0(void);
extern void func_00116820(void);
extern void *func_00116540(void *, exception_descriptor *, __eh_info *, int, int *);
extern void *func_00116468(void *, old_exception_table *);
extern char *func_00116790(int, char *, int);
extern word_type *func_00116688(unsigned, frame_state *, frame_state *);
extern void *func_00116710(int, void *, void *);
extern void *memcpy(void *, const void *, unsigned int);

static inline int in_reg_window (int reg, frame_state *udata) { return 0; }

/* Get the value of register REG as saved in UDATA, where SUB_UDATA is a
   frame called by UDATA or 0.  */

static inline void *
get_reg (unsigned reg, frame_state *udata, frame_state *sub_udata)
{
  return (void *)(ptr_type) *func_00116688 (reg, udata, sub_udata);
}

/* Retrieve the return address for frame UDATA.  */

static inline void *
get_return_addr (frame_state *udata, frame_state *sub_udata)
{
  return get_reg (udata->retaddr_column, udata, sub_udata);
}

void *func_00116828(struct eh_context *eh, void *pc, frame_state *my_udata,
		    frame_state **udata_p)
{
  frame_state *udata = *udata_p;
  frame_state ustruct;
  frame_state *sub_udata = &ustruct;
  void *saved_pc = pc;
  void *handler;
  void *handler_p;
  void *pc_p;
  frame_state saved_ustruct;
  int new_eh_model;
  int cleanup = 0;
  int only_cleanup = 0;
  int rethrow = 0;
  int saved_state = 0;
  __eh_info *eh_info = (__eh_info *)eh->info;

  /* Do we find a handler based on a re-throw PC? */
  if (eh->table_index != (void *) 0)
    rethrow = 1;

  handler = (void *) 0;
  for (;;)
    {
      frame_state *p = udata;
      udata = (frame_state *) func_00116790 ((int) pc, (char *) udata,
					     (int) sub_udata);
      sub_udata = p;

      /* If we couldn't find the next frame, we lose.  */
      if (! udata)
	break;

      if (udata->eh_ptr == 0)
        new_eh_model = 0;
      else
        new_eh_model = (((exception_descriptor *)(udata->eh_ptr))->
                                          runtime_id_field == NEW_EH_RUNTIME);

      if (rethrow)
        {
          rethrow = 0;
          handler = func_00116540 (eh->table_index, udata->eh_ptr,
                                   eh_info, 1, &cleanup);
          eh->table_index = (void *)0;
        }
      else
        if (new_eh_model)
          handler = func_00116540 (pc, udata->eh_ptr, eh_info,
                                   0, &cleanup);
        else
          handler = func_00116468 (pc, udata->eh_ptr);

      /* If we found one, we can stop searching, if its not a cleanup.
         for cleanups, we save the state, and keep looking. This allows
         us to call a debug hook if there are nothing but cleanups left. */
      if (handler)
	if (cleanup)
	  {
	    if (!saved_state)
	      {
		saved_ustruct = *udata;
		handler_p = handler;
		pc_p = pc;
		saved_state = 1;
		only_cleanup = 1;
	      }
	  }
	else
	  {
	    only_cleanup = 0;
	    break;
	  }

      /* Otherwise, we continue searching.  We subtract 1 from PC to avoid
	 hitting the beginning of the next region.  */
      pc = get_return_addr (udata, sub_udata) - 1;
    }

  if (saved_state)
    {
      udata = &saved_ustruct;
      handler = handler_p;
      pc = pc_p;
      if (only_cleanup)
        func_00116820 ();
    }

  /* If we haven't found a handler by now, this is an unhandled
     exception.  */
  if (! handler)
    func_00115FC0 ();

  eh->handler_label = handler;

  if (pc == saved_pc)
    /* We found a handler in the throw context, no need to unwind.  */
    udata = my_udata;
  else
    {
      int i;

      /* Unwind all the frames between this one and the handler by copying
	 their saved register values into our register save slots.  */

      /* Remember the PC where we found the handler.  */
      void *handler_pc = pc;

      /* Start from the throw context again.  */
      pc = saved_pc;
      memcpy (udata, my_udata, sizeof (*udata));

      while (pc != handler_pc)
	{
	  frame_state *p = udata;
	  udata = (frame_state *) func_00116790 ((int) pc, (char *) udata,
						 (int) sub_udata);
	  sub_udata = p;

	  for (i = 0; i < FIRST_PSEUDO_REGISTER; ++i)
	    if (i != udata->retaddr_column && udata->saved[i])
	      {
		/* If you modify the saved value of the return address
		   register on the SPARC, you modify the return address for
		   your caller's frame.  Don't do that here, as it will
		   confuse get_return_addr.  */
		if (in_reg_window (i, udata)
		    && udata->saved[udata->retaddr_column] == REG_SAVED_REG
		    && udata->reg_or_offset[udata->retaddr_column] == i)
		  continue;
		func_00116710 (i, udata, my_udata);
	      }

	  pc = get_return_addr (udata, sub_udata) - 1;
	}

      /* But we do need to update the saved return address register from
	 the last frame we unwind, or the handler frame will have the wrong
	 return address.  */
      if (udata->saved[udata->retaddr_column] == REG_SAVED_REG)
	{
	  i = udata->reg_or_offset[udata->retaddr_column];
	  if (in_reg_window (i, udata))
	    func_00116710 (i, udata, my_udata);
	}
    }
  /* udata now refers to the frame called by the handler frame.  */

  *udata_p = udata;
  return handler;
}
