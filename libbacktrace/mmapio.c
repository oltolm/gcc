/* mmapio.c -- File views using mmap.
   Copyright (C) 2012-2026 Free Software Foundation, Inc.
   Written by Ian Lance Taylor, Google.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

    (1) Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.

    (2) Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in
    the documentation and/or other materials provided with the
    distribution.

    (3) The name of the author may not be used to
    endorse or promote products derived from this software without
    specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
POSSIBILITY OF SUCH DAMAGE.  */

#include "config.h"

#include <errno.h>
#include <sys/types.h>
#ifndef _WIN32
#include <sys/mman.h>
#else
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <io.h>
#endif
#include <unistd.h>

#include "backtrace.h"
#include "internal.h"

#ifndef _WIN32

#ifndef HAVE_DECL_GETPAGESIZE
extern int getpagesize (void);
#endif

#ifndef MAP_FAILED
#define MAP_FAILED ((void *)-1)
#endif

#else

#define PROT_READ     1
#define PROT_WRITE    2
#define MAP_PRIVATE   1
#define MAP_ANONYMOUS 2
#define MAP_FAILED    NULL

/* mmap.c also uses getpagesize and mmap.  Don't take the POSIX names,
   which a program or another library may define.  */
#define getpagesize backtrace_getpagesize
#define mmap backtrace_mmap

int getpagesize (void);
void *mmap (void *addr, size_t length, int prot, int flags, int fd,
	    off_t offset);

/* MapViewOfFile requires offsets aligned to the allocation granularity,
   so report that as the page size.  */

int
getpagesize (void)
{
  SYSTEM_INFO si;

  GetSystemInfo (&si);
  return si.dwAllocationGranularity;
}

/* Only the two uses in libbacktrace are supported: anonymous memory
   when FD is negative, and read-only views of a file otherwise.  */

void *
mmap (void *addr ATTRIBUTE_UNUSED, size_t length, int prot,
      int flags ATTRIBUTE_UNUSED, int fd, off_t offset)
{
  HANDLE fh;
  uint64_t mapping_size;
  DWORD protect;
  DWORD access;
  HANDLE mapping;
  void *view;

  /* MapViewOfFile maps to the end of the file when LENGTH is 0.  */
  if (length == 0)
    {
      errno = EINVAL;
      return MAP_FAILED;
    }

  fh = fd < 0 ? INVALID_HANDLE_VALUE : (HANDLE) _get_osfhandle (fd);
  mapping_size = fd < 0 ? length : 0;
  protect = (prot & PROT_WRITE) ? PAGE_READWRITE : PAGE_READONLY;
  mapping = CreateFileMapping (fh, NULL, protect, (DWORD) (mapping_size >> 32),
			       (DWORD) mapping_size, NULL);
  if (mapping == NULL)
    {
      errno = ENOMEM;
      return MAP_FAILED;
    }

  if (fh != INVALID_HANDLE_VALUE)
    {
      BY_HANDLE_FILE_INFORMATION bhfi;
      uint64_t file_size;

      if (offset < 0 || !GetFileInformationByHandle (fh, &bhfi))
	{
	  CloseHandle (mapping);
	  errno = EINVAL;
	  return MAP_FAILED;
	}
      file_size = bhfi.nFileSizeLow | ((uint64_t) bhfi.nFileSizeHigh << 32);
      if ((uint64_t) offset >= file_size)
	{
	  CloseHandle (mapping);
	  errno = EINVAL;
	  return MAP_FAILED;
	}
      /* A file view cannot extend past the end of the file.  */
      if (length > file_size - (uint64_t) offset)
	length = file_size - (uint64_t) offset;
    }

  access = ((prot & PROT_WRITE) ? FILE_MAP_WRITE : 0) | FILE_MAP_READ;
  view = MapViewOfFile (mapping, access, (DWORD) ((uint64_t) offset >> 32),
			(DWORD) offset, length);
  CloseHandle (mapping);
  if (view == NULL)
    {
      errno = ENOMEM;
      return MAP_FAILED;
    }

  return view;
}

/* UnmapViewOfFile always unmaps a whole view, so ADDR must be the start
   of a view and LENGTH is ignored.  */

static int
munmap (void *addr, size_t length ATTRIBUTE_UNUSED)
{
  if (!UnmapViewOfFile (addr))
    {
      errno = EINVAL;
      return -1;
    }
  return 0;
}

#endif

/* This file implements file views and memory allocation when mmap is
   available.  */

/* Create a view of SIZE bytes from DESCRIPTOR at OFFSET.  */

int
backtrace_get_view (struct backtrace_state *state ATTRIBUTE_UNUSED,
		    int descriptor, off_t offset, uint64_t size,
		    backtrace_error_callback error_callback,
		    void *data, struct backtrace_view *view)
{
  size_t pagesize;
  unsigned int inpage;
  off_t pageoff;
  void *map;

  if ((uint64_t) (size_t) size != size)
    {
      error_callback (data, "file size too large", 0);
      return 0;
    }

  pagesize = getpagesize ();
  inpage = offset % pagesize;
  pageoff = offset - inpage;

  size += inpage;
  size = (size + (pagesize - 1)) & ~ (pagesize - 1);

  map = mmap (NULL, size, PROT_READ, MAP_PRIVATE, descriptor, pageoff);
  if (map == MAP_FAILED)
    {
      error_callback (data, "mmap", errno);
      return 0;
    }

  view->data = (char *) map + inpage;
  view->base = map;
  view->len = size;

  return 1;
}

/* Release a view read by backtrace_get_view.  */

void
backtrace_release_view (struct backtrace_state *state ATTRIBUTE_UNUSED,
			struct backtrace_view *view,
			backtrace_error_callback error_callback,
			void *data)
{
  union {
    const void *cv;
    void *v;
  } const_cast;

  const_cast.cv = view->base;
  if (munmap (const_cast.v, view->len) < 0)
    error_callback (data, "munmap", errno);
}
