/* mingw_pe_handle_generic_attribute: a thread-local variable may only be
   placed in .tls$, the one section that both GNU ld and lld put between
   _tls_start and _tls_end.  */
/* { dg-do compile { target *-*-mingw* } } */
/* { dg-require-effective-target tls_native } */

#define S(X) __attribute__ ((section (X)))

__thread int a S ("foo"); /* { dg-error "must be '.tls\\$'" } */
__thread int b S (".tls"); /* { dg-error "must be '.tls\\$'" } */
__thread int c S (".tls$AAA"); /* { dg-error "must be '.tls\\$'" } */
__thread int d S (".tls$foo"); /* { dg-error "must be '.tls\\$'" } */
__thread int e S (".tls$") = 1;
