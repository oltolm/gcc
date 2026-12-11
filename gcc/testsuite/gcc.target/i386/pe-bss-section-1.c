/* mingw_pe_section_type_flags: the grouped sections .bss$* are BSS, so
   only zero initializers are allowed in them.  */
/* { dg-do compile { target *-*-mingw* } } */

int x __attribute__ ((section (".bss$x"))) = 1; /* { dg-error "only zero initializers" } */
int y __attribute__ ((section (".bss$x"))) = 0;
