/* { dg-do compile { target x86_64-*-mingw* } } */
/* { dg-options "-O2 -fstack-clash-protection -mno-stack-arg-probe" } */

/* ix86_override_options_after_change_1: SEH unwind info cannot describe
   the stack-clash prologue (a push/pop probe in a noreturn function, a
   probe loop for a large frame), so -fstack-clash-protection is ignored
   with SEH, including when an optimize attribute requests it.  */

/* { dg-warning "not supported with SEH" "" { target *-*-* } 0 } */

__attribute__ ((noreturn)) void exit (int);
extern void foo (char *);

__attribute__ ((noreturn)) void
f1 (void)
{
  exit (1);
}

void
f2 (void)
{
  char buf[65536];
  foo (buf);
}

__attribute__ ((optimize ("stack-clash-protection"))) void
f3 (void)
{
  char buf[65536];
  foo (buf);
}
