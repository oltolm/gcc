typedef __UINTPTR_TYPE__ VALUE;

__attribute__((noreturn))
void
rexc_raise(VALUE mesg)
{
        __builtin_exit(0);
}
