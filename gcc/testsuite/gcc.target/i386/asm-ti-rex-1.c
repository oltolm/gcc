/* print_reg must diagnose a 16-byte operand in r8-r15 the same way as in
   a legacy register: with a warning, printing the 64-bit register name.  */
/* { dg-do compile { target { int128 && { ! ia32 } } } } */
/* { dg-options "-O2" } */

void
f (__int128 x)
{
  register __int128 r asm ("r8") = x;
  __asm volatile ("# %0" : : "r" (r));
} /* { dg-warning "unsupported size for integer register" } */

/* { dg-final { scan-assembler "# %r8\n" } } */
