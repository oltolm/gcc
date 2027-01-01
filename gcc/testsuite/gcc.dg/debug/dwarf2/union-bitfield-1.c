/* { dg-do compile } */
/* { dg-options "-gdwarf-5 -dA" } */

/* gen_field_die must use DW_AT_data_bit_offset, not DW_AT_bit_offset, for the
   bit-fields of a union in DWARF 5.  */

union U
{
  unsigned int x : 3;
  unsigned int y;
} u;

/* { dg-final { scan-assembler "DW_AT_data_bit_offset" } } */
/* { dg-final { scan-assembler-not "DW_AT_bit_offset" } } */
