/* mingw_pe_section_type_flags: TLS and non-TLS data must not share a
   section.  */
/* { dg-do compile { target *-*-mingw* } } */
/* { dg-require-effective-target tls_native } */

int e __attribute__ ((section (".tls$"))) = 1;
__thread int f __attribute__ ((section (".tls$"))) = 2; /* { dg-error "causes a section type conflict" } */
