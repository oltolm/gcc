/* Test program for the simple object functions.
   Copyright (C) 2026 Free Software Foundation, Inc.

   This file is part of the libiberty library, which is part of GCC.

   This file is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2 of the License, or
   (at your option) any later version.

   In addition to the permissions in the GNU General Public License, the
   Free Software Foundation gives you unlimited permission to link the
   compiled version of this file into combinations with other programs,
   and to distribute those combinations without any restriction coming
   from the use of this file.  (The General Public License restrictions
   do apply in other respects; for example, they cover modification of
   the file, and distribution when not linked into a combined
   executable.)

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street - Fifth Floor, Boston, MA 02110-1301, USA.
*/

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif
#include "libiberty.h"
#include "simple-object.h"
#include <stdio.h>
#include <fcntl.h>
#ifdef HAVE_STDLIB_H
#include <stdlib.h>
#endif
#ifdef HAVE_STRING_H
#include <string.h>
#endif
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

#ifndef O_BINARY
#define O_BINARY 0
#endif

#ifndef EXIT_SUCCESS
#define EXIT_SUCCESS 0
#endif

#ifndef EXIT_FAILURE
#define EXIT_FAILURE 1
#endif

/* COFF section names longer than 8 bytes are stored in the string table,
   which starts with its 4-byte size.  With these lengths the second name
   is at offset 1000004, which needs 7 decimal digits in "/nnnnnnn", and
   the third at 10000005, which needs the "//" base-64 form.  */

static const size_t name_lengths[] = { 999999, 9000000, 10 };

#define NSECTIONS (sizeof name_lengths / sizeof name_lengths[0])

static char *names[NSECTIONS];
static int found[NSECTIONS];

static int
check_section (void *data ATTRIBUTE_UNUSED, const char *name,
	       off_t offset ATTRIBUTE_UNUSED, off_t length ATTRIBUTE_UNUSED)
{
  size_t i;

  for (i = 0; i < NSECTIONS; i++)
    if (strcmp (name, names[i]) == 0)
      found[i]++;
  return 1;
}

static void
fail (const char *what, const char *errmsg)
{
  printf ("FAIL: %s: %s\n", what, errmsg ? errmsg : "unknown error");
  exit (EXIT_FAILURE);
}

/* Write a COFF object with long section names, read it back with
   simple_object_find_sections, and check that every name survives.  */

int
main (void)
{
  /* An x86_64 COFF file header with no sections; only its attributes
     are used.  */
  static const unsigned char header[20] = { 0x64, 0x86 };
  char *in_name = make_temp_file (".o");
  char *out_name = make_temp_file (".o");
  simple_object_read *sobj_read;
  simple_object_attributes *attrs;
  simple_object_write *sobj_write;
  const char *errmsg = NULL;
  int err;
  int fd;
  size_t i;
  int status = EXIT_SUCCESS;

  fd = open (in_name, O_RDWR | O_TRUNC | O_BINARY);
  if (fd < 0 || write (fd, header, sizeof header) != sizeof header)
    fail ("write header", NULL);
  sobj_read = simple_object_start_read (fd, 0, NULL, &errmsg, &err);
  if (sobj_read == NULL)
    fail ("simple_object_start_read", errmsg);
  attrs = simple_object_fetch_attributes (sobj_read, &errmsg, &err);
  if (attrs == NULL)
    fail ("simple_object_fetch_attributes", errmsg);
  simple_object_release_read (sobj_read);
  close (fd);

  sobj_write = simple_object_start_write (attrs, NULL, &errmsg, &err);
  if (sobj_write == NULL)
    fail ("simple_object_start_write", errmsg);
  for (i = 0; i < NSECTIONS; i++)
    {
      simple_object_write_section *section;

      names[i] = XNEWVEC (char, name_lengths[i] + 1);
      memset (names[i], 'a' + i, name_lengths[i]);
      names[i][name_lengths[i]] = '\0';
      section = simple_object_write_create_section (sobj_write, names[i], 0,
						    &errmsg, &err);
      if (section == NULL)
	fail ("simple_object_write_create_section", errmsg);
      errmsg = simple_object_write_add_data (sobj_write, section, "x", 1, 1,
					     &err);
      if (errmsg != NULL)
	fail ("simple_object_write_add_data", errmsg);
    }

  fd = open (out_name, O_RDWR | O_TRUNC | O_BINARY);
  if (fd < 0)
    fail ("open output", NULL);
  errmsg = simple_object_write_to_file (sobj_write, fd, &err);
  if (errmsg != NULL)
    fail ("simple_object_write_to_file", errmsg);
  simple_object_release_write (sobj_write);
  simple_object_release_attributes (attrs);

  sobj_read = simple_object_start_read (fd, 0, NULL, &errmsg, &err);
  if (sobj_read == NULL)
    fail ("simple_object_start_read", errmsg);
  errmsg = simple_object_find_sections (sobj_read, check_section, NULL, &err);
  if (errmsg != NULL)
    fail ("simple_object_find_sections", errmsg);
  simple_object_release_read (sobj_read);
  close (fd);

  for (i = 0; i < NSECTIONS; i++)
    if (found[i] != 1)
      {
	printf ("FAIL: section with %lu-byte name found %d times\n",
		(unsigned long) name_lengths[i], found[i]);
	status = EXIT_FAILURE;
      }
    else
      printf ("PASS: section with %lu-byte name\n",
	      (unsigned long) name_lengths[i]);

  unlink (in_name);
  unlink (out_name);
  return status;
}
