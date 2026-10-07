/* The MS ABI passes _Float16 in an SSE register, which needs SSE2:
   function_arg_ms_64 must report that instead of making LRA fail.  */
/* { dg-do compile { target { ! ia32 } } } */
/* { dg-options "-O2 -mno-sse2" } */

void __attribute__ ((ms_abi)) g (_Float16);

void __attribute__ ((ms_abi))
f (_Float16 x) /* { dg-error "SSE register argument with SSE2 disabled" } */
{
  g (x);
}
