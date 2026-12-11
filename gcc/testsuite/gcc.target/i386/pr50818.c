/* PR target/50818 */
/* fold_builtin_next_arg must reject va_start of a va_list whose ABI differs
   from the ABI of the containing function: the function saves its incoming
   arguments for its own ABI only.  */
/* { dg-do compile { target { lp64 || llp64 } } } */

#if defined (_WIN32) || defined (__CYGWIN__)
#define DEFAULT_ABI ms_abi
#define OTHER_ABI sysv_abi
#else
#define DEFAULT_ABI sysv_abi
#define OTHER_ABI ms_abi
#endif

int __attribute__ ((sysv_abi))
ms_in_sysv (int n, ...)
{
  __builtin_ms_va_list ap;
  __builtin_ms_va_start (ap, n); /* { dg-error "used in a function with a different calling convention" } */
  __builtin_ms_va_end (ap);
  return n;
}

int __attribute__ ((ms_abi))
sysv_in_ms (int n, ...)
{
  __builtin_sysv_va_list ap;
  __builtin_sysv_va_start (ap, n); /* { dg-error "used in a function with a different calling convention" } */
  __builtin_sysv_va_end (ap);
  return n;
}

int __attribute__ ((OTHER_ABI))
default_in_other (int n, ...)
{
  __builtin_va_list ap;
  __builtin_va_start (ap, n); /* { dg-error "used in a function with a different calling convention" } */
  __builtin_va_end (ap);
  return n;
}

int __attribute__ ((ms_abi))
ms_in_ms (int n, ...)
{
  __builtin_ms_va_list ap;
  __builtin_ms_va_start (ap, n);
  __builtin_ms_va_end (ap);
  return n;
}

int __attribute__ ((sysv_abi))
sysv_in_sysv (int n, ...)
{
  __builtin_sysv_va_list ap;
  __builtin_sysv_va_start (ap, n);
  __builtin_sysv_va_end (ap);
  return n;
}

int __attribute__ ((DEFAULT_ABI))
default_in_default (int n, ...)
{
  __builtin_va_list ap;
  __builtin_va_start (ap, n);
  __builtin_va_end (ap);
  return n;
}
