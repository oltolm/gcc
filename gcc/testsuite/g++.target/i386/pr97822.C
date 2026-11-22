// PR target/97822
// { dg-do compile { target x86_64-*-mingw* } }
// { dg-options "-O1 -mstackrealign" }

// h must save xmm6-xmm15 around the call to the sysv_abi f.  With
// -mstackrealign, SEH realigned the stack for those saves and ICEd in
// choose_baseaddr; neither function may realign the stack.

struct A { int a, b, c; };

void k (A);

[[gnu::sysv_abi]] void f () { k (A ()); }

void h () { f (); }

// { dg-final { scan-assembler-not "and\[lq\]?\[^\\n\]*-16,\[^\\n\]*sp" } }
