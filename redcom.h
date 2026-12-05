/*

Header-only library for flexible build scripts.
Copyright (C) 2026  RedVel

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

#ifndef REDCOM_H_
#define REDCOM_H_

/* TODO: add support for more flag types. */

#include <stddef.h>

#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>

#if defined(__linux__)

#include <sys/wait.h>

#endif /* __linux__ */

#include <time.h>
#include <unistd.h>

#if defined __STDC_VERSION__
#define REDCOM_STDC __STDC_VERSION__
#endif /* __STDC_VERSION__ */

#ifndef REDCOM_STDC
#define REDCOM_STDC 0L
#endif /* REDCOM_STDC */

#if REDCOM_STDC < 202311
#define nullptr (void *) 0
#endif /* REDCOM_STDC < 202311 */

/*
  #macro RED_DEF: "A prefix for all functions in redcom. If undefined, it is defined to be nothing so it doesn't cause compilation error when undefined."
*/
#ifndef RED_DEF
#define RED_DEF
#endif /* RED_DEF */

#ifndef RED_VAR
#define RED_VAR
#endif /* RED_VAR */

#ifndef REDCOM_ARRAY_DEFAULT_RESERVE
#define REDCOM_ARRAY_DEFAULT_RESERVE 64
#endif /* REDCOM_ARRAY_DEFAULT_RESERVE */

#ifndef REDCOM_ARENA_DEFAULT_RESERVE
#define REDCOM_ARENA_DEFAULT_RESERVE 1024
#endif /* REDCOM_ARENA_DEFAULT_RESERVE */

#ifdef __GNUC__
#define REDCOM_PURE __attribute__ ((pure))
#define REDCOM_CONST __attribute__ ((const))
#define REDCOM_RETURNS_NONNULL __attribute__ ((returns_nonnull))
#define REDCOM_NORETURN __attribute__ ((noreturn))

/*
  `string_index` - the index of the format string argument (indices
  start from 1, not 0)
  `first_to_check` - the index of the first argument that is to be
  checked against the format string (indices start from 1, not 0)
*/
#define REDCOM_FORMAT(string_index, first_to_check) __attribute__ ((format (printf, (string_index), (first_to_check))))

#define REDCOM_NONNULL_ONE(first) __attribute__ ((nonnull ((first))))
#define REDCOM_NONNULL_TWO(first, second) __attribute__ ((nonnull ((first), (second))))
#define REDCOM_NONNULL_THREE(first, second, third) __attribute__ ((nonnull ((first), (second), (third))))
#define REDCOM_NONNULL_FOUR(first, second, third, fourth) __attribute__ ((nonnull ((first), (second), (third), (fourth))))
#define REDCOM_NONNULL_FIVE(first, second, third, fourth, fifth) __attribute__ ((nonnull ((first), (second), (third), (fourth), (fifth))))

#define REDCOM_BUILTIN_UNREACHABLE() __builtin_unreachable()
#define REDCOM_BUILTIN_STATIC_ASSERT(condition, message) _Static_assert(condition, message)
#endif /* __GNUC__ */

#ifndef REDCOM_PURE
#define REDCOM_PURE
#endif /* REDCOM_PURE */

#ifndef REDCOM_CONST
#define REDCOM_CONST
#endif /* REDCOM_CONST */

#ifndef REDCOM_RETURNS_NONNULL
#define REDCOM_RETURNS_NONNULL
#endif /* REDCOM_RETURNS_NONNULL */

#ifndef REDCOM_NORETURN
#define REDCOM_NORETURN
#endif /* REDCOM_NORETURN */

#ifndef REDCOM_FORMAT
#define REDCOM_FORMAT(string_index, first_to_check)
#endif /* REDCOM_FORMAT */

#ifndef REDCOM_NONNULL_ONE
#define REDCOM_NONNULL_ONE(first)
#endif /* REDCOM_NONNULL_ONE */

#ifndef REDCOM_NONNULL_TWO
#define REDCOM_NONNULL_TWO(first, second)
#endif /* REDCOM_NONNULL_TWO */

#ifndef REDCOM_NONNULL_THREE
#define REDCOM_NONNULL_THREE(first, second, third)
#endif /* REDCOM_NONNULL_THREE */

#ifndef REDCOM_NONNULL_FOUR
#define REDCOM_NONNULL_FOUR(first, second, third, fourth)
#endif /* REDCOM_NONNULL_FOUR */

#ifndef REDCOM_NONNULL_FIVE
#define REDCOM_NONNULL_FIVE(first, second, third, fourth, fifth)
#endif /* REDCOM_NONNULL_FIVE */

#ifndef REDCOM_BUILTIN_UNREACHABLE
#define REDCOM_BUILTIN_UNREACHABLE()
#endif /* REDCOM_BUILTIN_UNREACHABLE */

#ifndef REDCOM_BUILTIN_STATIC_ASSERT
#define REDCOM_BUILTIN_STATIC_ASSERT(condition, message)
#endif /* REDCOM_BUILTIN_STATIC_ASSERT */

/*
  ############################################################
  ################## STANDARD LIBRARY USAGE ##################
  ############################################################

  The following functions from the standard library have an
  implementation in Redcom, and may be replaced by the user if they so
  wish: `memcpy`, `memmove`, `memset`, `strlen`, `strcmp`, `strncmp`,
  and `memcmp`.

  This may be useful if <string.h> is undesirable or otherwise
  unavilable. Additionally, custom implementations might turn out
  faster with some optimizations.

  The replacements in Redcom are as follows:
  1) `memcpy`  has been implemented as `redcom_memory_copy_sized`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_MEMORY_COPY`
  2) `memmove`  has been implemented as `redcom_memory_move_sized`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_MEMORY_MOVE`
  3) `memset`  has been implemented as `redcom_memory_set_sized`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_MEMORY_SET`
  4) `strlen`  has been implemented as `redcom_cstring_length`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_CSTRING_LENGTH`
  5) `strcmp`  has been implemented as `redcom_cstring_unsized_compare`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_CSTRING_UNSIZED_COMPARE`
  6) `strncmp` has been implemented as `redcom_cstring_sized_compare`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_CSTRING_SIZED_COMPARE`
  7) `memcmp`  has been implemented as `redcom_memory_sized_compare`,
      and function calls aren't used directly, instead going
      through the macro `REDCOM_MEMORY_SIZED_COMPARE`
*/

#ifndef REDCOM_MEMORY_COPY
/* #define REDCOM_MEMORY_COPY memcpy */
#define REDCOM_MEMORY_COPY redcom_memory_copy_sized
#endif /* REDCOM_MEMORY_COPY */

#ifndef REDCOM_MEMORY_MOVE
#define REDCOM_MEMORY_MOVE memmove
#endif /* REDCOM_MEMORY_MOVE */

#ifndef REDCOM_MEMORY_SET
#define REDCOM_MEMORY_SET memset
#endif /* REDCOM_MEMORY_SET */

#ifndef REDCOM_CSTRING_LENGTH
#define REDCOM_CSTRING_LENGTH strlen
#endif /* REDCOM_CSTRING_LENGTH */

#ifndef REDCOM_CSTRING_UNSIZED_COMPARE
#define REDCOM_CSTRING_UNSIZED_COMPARE strcmp
#endif /* REDCOM_CSTRING_UNSIZED_COMPARE */

#ifndef REDCOM_CSTRING_SIZED_COMPARE
#define REDCOM_CSTRING_SIZED_COMPARE strncmp
#endif /* REDCOM_CSTRING_SIZED_COMPARE */

#ifndef REDCOM_MEMORY_SIZED_COMPARE
#define REDCOM_MEMORY_SIZED_COMPARE memcmp
#endif /* REDCOM_MEMORY_SIZED_COMPARE */

#ifndef REDCOM_CSTRING_SIZED_PRINT_FORMAT_VA_LIST
#define REDCOM_CSTRING_SIZED_PRINT_FORMAT_VA_LIST redcom_cstring_sized_print_format_va_list
#endif /* REDCOM_CSTRING_SIZED_PRINT_FORMAT_VA_LIST */

#if defined(__WIN32)

typedef __int8 i8;
typedef __int16 i16;
typedef __int32 i32;
typedef __int64 i64;

typedef unsigned __int8 u8;
typedef unsigned __int16 u16;
typedef unsigned __int32 u32;
typedef unsigned __int64 u64;

#define I64_FMT "%lld"
#define U64_FMT "%llu"

typedef __int64 RedcomFileSize;

#define REDCOM_FILE_SIZE_FMT "%lld"

#endif /* __WIN32 */

#if defined(__linux__)

typedef __int8_t i8;
typedef __int16_t i16;
typedef __int32_t i32;
typedef __int64_t i64;

typedef __uint8_t u8;
typedef __uint16_t u16;
typedef __uint32_t u32;
typedef __uint64_t u64;

#define I64_FMT "%ld"
#define U64_FMT "%lu"

typedef __int64_t RedcomFileSize;

#define REDCOM_FILE_SIZE_FMT "%ld"

#endif /* __linux__ */

#ifndef bool
typedef u8 boolean;
#else
typedef bool boolean;
#endif /* bool */

#ifndef true
#define true 1
#endif /* true */

#ifndef false
#define false 0
#endif /* false */

/*
  Fallback for offsetof.
*/
#define REDCOM_OFFSET_OF_FALLBACK(type, member) \
  (size_t) &((type *) (0))->member

#ifndef REDCOM_OFFSET_OF
#ifdef offsetof
#define REDCOM_OFFSET_OF offsetof
#endif /* offsetof */
#endif /* REDCOM_OFFSET_OF */

#ifndef REDCOM_OFFSET_OF
#define REDCOM_OFFSET_OF REDCOM_OFFSET_OF_FALLBACK
#endif /* REDCOM_OFFSET_OF */


/*
  For calculating the size of a member variable. Could be useful for
  static assertions.
*/
#define REDCOM_SIZE_OF_MEMBER(type, member)     \
  sizeof ((type *)0)->member

/*
  ############################################################
  ####################### ARRAY TYPES ########################
  ############################################################
*/

/* RedcomElement - void */
/* RedcomArray   - array of (RedcomElement) */
typedef void RedcomElement;
typedef void RedcomArray;

/* RedcomCommand - array of (const char *) */
typedef RedcomArray RedcomCommandGeneric;

/* RedcomString     - array of (char)  */
/* RedcomStringView - array of (char)  */
typedef RedcomArray RedcomStringGeneric;
typedef RedcomArray RedcomStringViewGeneric;

/* RedcomRegion - array of (char) */
/* RedcomArena  - array of (Region) */
typedef RedcomArray RedcomArenaGeneric;
typedef RedcomArray RedcomRegionGeneric;

/* RedcomFlag  - a representation of a command-line argument. */
/* RedcomFlags - array of (RedcomFlag). */
/* RedcomArgs  - array of (const char *). */
typedef struct RedcomFlag RedcomFlag;
typedef RedcomArray RedcomFlagsGeneric;
typedef RedcomArray RedcomArgsGeneric;

#if defined(__linux__)

/* RedcomProcesses  - array of pid_t. */
typedef RedcomArray RedcomProcessesGeneric;

#endif /* __linux__ */

/*
  TODO: Documentation
*/
#define redcom_array_view_make_inside(type)     \
  type *first;                                  \
  size_t count

/*
  TODO: Documentation
*/
#define redcom_array_dynamic_make_inside(type)  \
  type *first;                                  \
  size_t count;                                 \
  size_t reserved

/*
  TODO: Documentation
*/
#define redcom_array_view_iterator_make_inside(type)    \
  type *first;                                          \
  size_t count;                                         \
  type *iterator

/*
  TODO: Documentation
*/
#define redcom_array_dynamic_iterator_make_inside(type) \
  type *first;                                          \
  size_t count;                                         \
  size_t reserved;                                      \
  type *iterator

/*
  TODO: Documentation
*/
#define redcom_array_view_make(type, name)      \
  struct {                                      \
    redcom_array_view_make_inside(type);        \
  } name

/*
  TODO: Documentation
*/
#define redcom_array_dynamic_make(type, name)   \
  struct {                                      \
    redcom_array_dynamic_make_inside(type);     \
  } name

/*
  TODO: Documentation
*/
#define redcom_array_view_iterator_make(type, name)     \
  struct {                                              \
    redcom_array_view_iterator_make_inside(type);       \
  } name

/*
  TODO: Documentation
*/
#define redcom_array_dynamic_iterator_make(type, name)  \
  struct {                                              \
    redcom_array_dynamic_iterator_make_inside(type);    \
  } name

typedef redcom_array_view_make(RedcomElement, RedcomArrayViewHeader);
typedef redcom_array_dynamic_make(RedcomElement, RedcomArrayDynamicHeader);

typedef redcom_array_dynamic_make(char, RedcomString);
typedef redcom_array_view_make(const char, RedcomStringView);

typedef redcom_array_dynamic_make(const char *, RedcomCommand);

typedef redcom_array_dynamic_make(unsigned char, RedcomRegion);
typedef redcom_array_dynamic_make(RedcomRegion, RedcomArena);

#if defined(__linux__)

typedef redcom_array_dynamic_make(pid_t, RedcomProcesses);

#endif /* __linux__ */

/*
  ############################################################
  ########################## FLAGS ###########################
  ############################################################
*/

/*
  RedcomFlagType - currently supports the following:
  1) on / off (boolean)
  2) number   (u64)
  3) cstring  (const char *)
*/
typedef enum {
  REDCOM_FLAG_TYPE_BOOLEAN = 0,
  REDCOM_FLAG_TYPE_UNSIGNED_64,
  REDCOM_FLAG_TYPE_CSTRING,
  REDCOM_FLAG_TYPE_COUNT
} RedcomFlagType;

REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_FLAG_TYPE_COUNT == 3, "Supported flag type count has changed. Update relevant structs and functions accordingly.");

typedef union {
  boolean on;
  u64 number;
  const char *cstring;
} RedcomFlagValue;

struct RedcomFlag {
  const char *name_short, *name_long, *description;
  RedcomFlagType type;
  boolean parsed, mandatory;
  u8 padding[2];
  RedcomFlagValue value, default_value;
};

REDCOM_BUILTIN_STATIC_ASSERT(sizeof(RedcomFlag) == 48, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_OFFSET_OF(RedcomFlag, padding) == 30, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_SIZE_OF_MEMBER(RedcomFlag, padding) == 2, "Flag struct has changed. Update relevant functions accordingly.");

typedef redcom_array_dynamic_make(RedcomFlag, RedcomFlags);
typedef redcom_array_dynamic_iterator_make(const char *, RedcomArgs);

#define setup_args(args, argc, argv)                    \
  do {                                                  \
    REDCOM_MEMORY_SET((args), 0, sizeof *(args));       \
    (args)->first = (const char **) argv;               \
    (args)->count = (size_t) argc;                      \
  } while (0)

/*
  ############################################################
  ##################### ARRAY OPERATIONS #####################
  ############################################################
*/

/* For computing the length of C array - NOT for the length of a RedcomArray. */
#define REDCOM_ARRAY_LENGTH(array) sizeof (array) / sizeof *(array)

#define REDCOM_LOCATION __FILE__, __LINE__
#define REDCOM_ARRAY_ARGUMENT(array) (array), sizeof *(array)->first

/*
  TODO: Documentation

  Zero-initializes `array`, sets its `first` to `first`, its
  `element_size` to `element_size`, and its `count` to `count`.

  As a function, this is mainly to be used internally in Redcom, but
  should be useful through macros for code using the library, notably
  through `redcom_array_init_from_memory_sized` for initializing
  custom-defined array types (RedcomArray-like) and
  `redcom_string_init_from_memory_sized` for a RedcomString-like type.
*/
RED_DEF void redcom_array_init_from_memory_sized_function(RedcomArray *array, const RedcomElement *first, size_t count);

#define redcom_array_init_from_memory_sized(array, pointer_to_first, count) \
  redcom_array_init_from_memory_sized_function((array), (pointer_to_first), (count));

#define redcom_string_init_from_memory_sized(array, pointer_to_first, count) \
  redcom_array_init_from_memory_sized_function((array), (pointer_to_first), (count));

/*
  Zero-initializes `array`, sets its `first` to `first`, its
  `element_size` to `element_size`, and its `count` to the length of
  `first`as a cstring divided by `element_size`.

  As a function, this is mainly to be used internally in Redcom, but
  should be useful through macros for code using the library, notably
  through `redcom_array_init_from_memory_unsized` for initializing
  custom-defined array types (RedcomArray-like) and
  `redcom_string_init_from_memory_unsized` for a RedcomString-like
  type.
*/
RED_DEF void redcom_array_init_from_memory_unsized_function(RedcomArray *array, const RedcomElement *first, size_t element_size);

#define redcom_array_init_from_memory_unsized(array, pointer_to_first) \
  redcom_array_init_from_memory_unsized_function((array), (pointer_to_first), sizeof *(array)->first);

#define redcom_string_init_from_memory_unsized(array, pointer_to_first) \
  redcom_array_init_from_memory_unsized_function((array), (pointer_to_first), sizeof *(array)->first);

/*
  Makes sure `array` has AT LEAST `new_reserve` for its `reserved`, to
  ensure space isn't lacking for an allocation. Also useful for
  ensuring pointers don't get invalidated.

  Intended to be used through the macro `redcom_array_reserve`.
*/
RED_DEF void redcom_array_reserve_function(RedcomArray *array, size_t element_size, size_t new_reserve, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_array_reserve(array, new_reserve)        \
  redcom_array_reserve_function((array), sizeof *(array)->first, (new_reserve), __FILE__, __LINE__)

/*
  Makes sure `array` has EXACTLY `new_reserve` for its `reserved`, to
  ensure space isn't lacking for an allocation. Also useful for
  ensuring pointers don't get invalidated.

  Intended to be used through the macro `redcom_array_reserve`.
*/
RED_DEF void redcom_array_reserve_exact_function(RedcomArray *array, size_t element_size, size_t new_reserve, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_array_reserve_exact(array, new_reserve)                  \
  redcom_array_reserve_exact_function((array), sizeof *(array)->first, (new_reserve), __FILE__, __LINE__)

/*
  Inserts `new_element` into `array`.

  Intended to be used through the macro `redcom_array_insert`.
*/
RED_DEF void redcom_array_insert_function(RedcomArray *array, size_t element_size, const RedcomElement *new_element, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_array_insert_by_pointer(array, new_element) \
  redcom_array_insert_function((array), sizeof *(array)->first, (new_element), __FILE__, __LINE__)

#define redcom_array_insert(array, new_element)         \
  do {                                                  \
    redcom_array_reserve((array), (array)->count + 1);  \
    (array)->first[(array)->count++] = (new_element);   \
  } while (0)

/*
  Inserts `new_elements` (should be `new_elements_count` long, that is `new_elements_count` * `element_size` bytes long) into `array`.

  Intended to be used through the macro `redcom_array_insert_many`.
*/
RED_DEF void redcom_array_insert_many_function(RedcomArray *array, size_t element_size, const RedcomElement *new_elements, size_t new_elements_count, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 3, 5);

#define redcom_array_insert_many(array, new_elements, new_elements_count) \
  redcom_array_insert_many_function((array), sizeof *(array)->first, (new_elements), (new_elements_count), __FILE__, __LINE__)

/*
  Inserts various new elements, passed as variadic arguments, into
  `array`.
*/
RED_DEF void redcom_array_insert_many_variadic(RedcomArray *array, size_t element_size, const char *file, unsigned int line, ...) REDCOM_NONNULL_TWO(1, 3);

/*
  Inserts various new elements, passed as va_list `new_elements`, into
  `array`.
*/
RED_DEF void redcom_array_insert_many_va_list(RedcomArray *array, size_t element_size, const char *file, unsigned int line, va_list new_elements) REDCOM_NONNULL_TWO(1, 3);

/* TODO: Macros */

/*
  Removes element at `index` in `array` without maintaining
  order. Doesn't check bounds.
*/
RED_DEF void redcom_array_remove_unordered_no_check_function(RedcomArray *array, size_t element_size, size_t index) REDCOM_NONNULL_ONE(1);

#define redcom_array_remove_unordered_no_check(array, index)    \
  redcom_array_remove_unordered_no_check_function((array), sizeof *(array)->first, (index))

/*
  Removes element at `index` in `array` without maintaining
  order. Checks bounds. Returns `true` if removal was successful,
  returns `false` otherwise.
*/
RED_DEF boolean redcom_array_remove_unordered_function(RedcomArray *array, size_t element_size, size_t index) REDCOM_NONNULL_ONE(1);

#define redcom_array_remove_unordered(array, index)     \
  redcom_array_remove_unordered_function((array), sizeof *(array)->first, (index))

/*
  Removes elements from `start` to `end` in `array`, including `start`
  and excluding `end`, without maintaining order. Checks
  bounds. Returns `true` if removal was successful, returns `false`
  otherwise.
*/
RED_DEF boolean redcom_array_remove_range_unordered_function(RedcomArray *array, size_t element_size, size_t start, size_t end) REDCOM_NONNULL_ONE(1);

#define redcom_array_remove_range_unordered(array, start, end)      \
  redcom_array_remove_range_unordered_function((array), sizeof *(array)->first, (start), (end))

/*
  Removes elements at each `index` in `indices` for `indices_count`
  without maintaining order. Checks bounds. Returns `true` if all
  removals were successful, returns `false` otherwise.
*/
RED_DEF boolean redcom_array_remove_many_unordered_function(RedcomArray *array, size_t element_size, size_t *indices, size_t indices_count) REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_remove_many_unordered(array, indices, indices_count) \
  redcom_array_remove_many_unordered_function((array), sizeof *(array)->first, (indices), (indices_count))

/*
  Removes element at `index` in `array` while maintaining
  order. Doesn't check bounds. Returns `true` if removal was
  successful, returns `false` otherwise.
*/
RED_DEF void redcom_array_remove_ordered_no_check_function(RedcomArray *array, size_t element_size, size_t index) REDCOM_NONNULL_ONE(1);

#define redcom_array_remove_ordered_no_check(array, index)              \
  redcom_array_remove_ordered_no_check_function((array), sizeof *(array)->first, (index))

/*
  Removes element at `index` in `array` while maintaining
  order. Checks bounds. Returns `true` if removal was successful,
  returns `false` otherwise.
*/
RED_DEF boolean redcom_array_remove_ordered_function(RedcomArray *array, size_t element_size, size_t index) REDCOM_NONNULL_ONE(1);

#define redcom_array_remove_ordered(array, index)      \
  redcom_array_remove_ordered_function((array), sizeof *(array)->first, (index))

/*
  Removes elements from `start` to `end` in `array`, including `start`
  and excluding `end`, while maintaining order. Checks bounds. Returns
  `true` if removal was successful, returns `false` otherwise.
*/
RED_DEF boolean redcom_array_remove_range_ordered_function(RedcomArray *array, size_t element_size, size_t start, size_t end) REDCOM_NONNULL_ONE(1);

#define redcom_array_remove_range_ordered(array, start, end)            \
  redcom_array_remove_range_ordered_function((array), sizeof *(array)->first, (start), (end))

/*
  Removes elements at each `index` in `indices` for `indices_count`
  while maintaining order. Checks bounds. Returns `true` if all
  removals were successful, returns `false` otherwise.
*/
RED_DEF boolean redcom_array_remove_many_ordered_function(RedcomArray *array, size_t element_size, size_t *indices, size_t indices_count) REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_remove_many_ordered(array, indices, indices_count) \
  redcom_array_remove_many_ordered_function((array), sizeof *(array)->first, (indices), (indices_count))

/*
  Displays `array` as a dynamic array of cstrings. Intended to be used
  with commands.
*/
RED_DEF void redcom_array_string_display_function(const RedcomArray *array, size_t element_size) REDCOM_NONNULL_ONE(1);

#define redcom_array_string_display(array)      \
  redcom_array_string_display_function((array), sizeof *(array)->first)

/*
  ############################################################
  #################### COMMAND OPERATIONS ####################
  ############################################################
*/

/*
  Inserts to `command` the variadic arguments passed in. Equivalent to
  calling `redco_array_insert_many_variadic`.
*/
RED_DEF void redcom_command_insert_function(RedcomCommandGeneric *command, size_t element_size, const char *file, unsigned int line, ...) REDCOM_NONNULL_TWO(1, 3);

#if REDCOM_STDC >= 199901

#define redcom_command_insert(command, ...)                             \
  redcom_array_insert_many((command), ((const char *[]) {__VA_ARGS__}), REDCOM_ARRAY_LENGTH(((const char *[]) {__VA_ARGS__})));

#endif /* REDCOM_STDC >= 199901 */

/*
  Dispalys `command` as a dynamic array of cstrings. Equivalent to
  calling `redcom_array_string_display`.
*/
RED_DEF void redcom_command_display_function(const RedcomCommandGeneric *command, size_t element_size) REDCOM_NONNULL_ONE(1);

#define redcom_command_display(command)                                 \
  redcom_command_display_function(command, sizeof *(command)->first)

#if defined(__linux__)

/*
  Calls the operating system to run `command` as a command (with
  arguments), and clears it for reuse, as well as optionally
  displaying `command`.

  Returns `true` if the command ran successfully, `false` otherwise.

  Intended to be used through the macro `redcom_command_run`.
*/
RED_DEF boolean redcom_command_run_function(RedcomCommandGeneric *command, size_t element_size, boolean display, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_command_run(command, display)                            \
  redcom_command_run_function((command), sizeof *(command)->first, (display), __FILE__, __LINE__)

/*
  Calls the operating system to run `command` as a command, and
  optionally displays it. Doesn't clear `command` for reuse, and
  requires `command` to be null-terminated. Intended for internal use.

  Returns `true` if the command ran successfully, `false` otherwise.
*/
RED_DEF boolean redcom_command_run_call_command_function(RedcomCommandGeneric *command, size_t element_size, boolean display, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_command_run_call_command(command, display)               \
  redcom_command_run_call_command_function((command), sizeof *(command)->first, (display), __FILE__, __LINE__)

/*
  TODO: documentation
*/
RED_DEF boolean redcom_command_run_async_function(RedcomCommandGeneric *command, size_t element_size, RedcomProcessesGeneric *processes, size_t process_size, boolean display, const char *file, unsigned int line);

#define redcom_command_run_async(command, processes, display)           \
  redcom_command_run_async_function((command), sizeof *(command)->first, (processes), sizeof *(processes)->first, (display), __FILE__, __LINE__)

/*
  TODO: documentation
*/
RED_DEF boolean redcom_command_run_call_command_async_function(RedcomCommandGeneric *command, size_t element_size, RedcomProcessesGeneric *processes, size_t process_size, boolean display, const char *file, unsigned int line);

#define redcom_command_run_call_command_async(command, processes, display) \
  redcom_command_run_call_command_async_function((command), sizeof *(command)->first, (processes), sizeof *(processes)->first, (display), __FILE__, __LINE__)

/*
  TODO: documentation
*/
RED_DEF boolean redcom_process_wait_function(RedcomElement *process, const char *file, unsigned int line);

#define redcom_process_wait(process)                            \
  redcom_process_wait_function((process), __FILE__, __LINE__)

/*
  TODO: documentation
*/
RED_DEF boolean redcom_processes_flush_function(RedcomProcessesGeneric *processes, size_t element_size, const char *file, unsigned int line);

#define redcom_processes_flush(processes)                               \
  redcom_processes_flush_function((processes), sizeof *(processes)->first, __FILE__, __LINE__)

#endif /* __linux__ */

/*
  ############################################################
  ##################### ARRAY OPERATIONS #####################
  ############################################################
*/

/*
  Sets the `iterator` index of `array` to `index`, with bounds
  checking. Returns `true` if `index` is within bounds, `false`
  otherwise.
*/
RED_DEF boolean redcom_array_iterator_to_index_function(RedcomArray *array, size_t element_size, RedcomElement *iterator, size_t index) REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_to_index(array, index)                    \
  redcom_array_iterator_to_index_function((array), sizeof *(array)->first, &(array)->iterator, (index))

/*
  Sets the `iterator` index of `array` to 0, with bounds
  checking. Returns `true` if 0 is within bounds (if the array has at
  least one element), `false` otherwise.
*/
RED_DEF boolean redcom_array_iterator_first_function(RedcomArray *array, size_t element_size, RedcomElement *iterator) REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_first(array)                              \
  redcom_array_iterator_first_function((array), sizeof *(array)->first, &(array)->iterator)

/*
  Increments the `iterator` index of `array` with bounds
  checking. Returns `true` if the new iterator index is within bounds,
  `false` otherwise.
*/
RED_DEF boolean redcom_array_iterator_next_function(RedcomArray *array, size_t element_size, RedcomElement *iterator) REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_next(array)                               \
  redcom_array_iterator_next_function((array), sizeof *(array)->first, &(array)->iterator)

/*
  Decrements the `iterator` index of `array` with bounds
  checking. Returns `true` if the new iterator index is within bounds,
  `false` otherwise.
*/
RED_DEF boolean redcom_array_iterator_prev_function(RedcomArray *array, size_t element_size, RedcomElement *iterator) REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_prev(array)                               \
  redcom_array_iterator_prev_function((array), sizeof *(array)->first, &(array)->iterator)

/*
  Returns the element at `index` if it's within bounds. Returns a NULL
  pointer otherwise.
*/
RED_DEF RedcomElement *redcom_array_iterator_peek_index_no_check_function(const RedcomArray *array, size_t element_size, size_t index) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_array_iterator_peek_index_no_check(array, index)         \
  redcom_array_iterator_peek_index_no_check_function((array), sizeof *(array)->first, (index))

/*
  Returns the element right after the `iterator` index if it is within
  bounds. Returns a NULL pointer otherwise.
*/
RED_DEF RedcomElement *redcom_array_iterator_peek_next_no_check_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_peek_next_no_check(array)                 \
  redcom_array_iterator_peek_next_no_check_function((array), sizeof *(array)->first, &(array)->iterator)

/*
  Returns the element exactly `count` after the `iterator` index if it
  is within bounds. Returns a NULL pointer otherwise.
*/
RED_DEF RedcomElement *redcom_array_iterator_peek_forward_no_check_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, size_t count) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_peek_forward_no_check(array, count)       \
  redcom_array_iterator_peek_forward_no_check_function((array), sizeof *(array)->first, &(array)->iterator, (count))

/*
  Returns the element right before the `iterator` index if it is
  within bounds. Returns a NULL pointer otherwise.
*/
RED_DEF RedcomElement *redcom_array_iterator_peek_prev_no_check_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_iterator_peek_prev_no_check(array)                 \
  redcom_array_iterator_peek_prev_no_check_function((array), sizeof *(array)->first, &(array)->iterator)

/*
  Sets `result` to the element at `index` if it's within bounds, or to
  a NULL pointer otherwise. Returns `true` it was within bounds,
  returns `false` otherwise.
*/
RED_DEF boolean redcom_array_iterator_peek_index_function(const RedcomArray *array, size_t element_size, size_t index, RedcomElement *result) REDCOM_NONNULL_TWO(1, 4);

#define redcom_array_iterator_peek_index(array, index, result)          \
  redcom_array_iterator_peek_index_function((array), sizeof *(array)->first, (index), (result))

/*
  Sets `result` to the element right after the `iterator` index if it
  is within bounds, or to a NULL pointer otherwise. Returns `true` it
  was within bounds, returns `false` otherwise.
*/
RED_DEF boolean redcom_array_iterator_peek_next_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, RedcomElement *result) REDCOM_NONNULL_THREE(1, 3, 4);

#define redcom_array_iterator_peek_next(array, result)                  \
  redcom_array_iterator_peek_next_function((array), sizeof *(array)->first, &(array)->iterator, (result))

/*
  Sets `result` to the element exactly `count` after the `iterator`
  index if it is within bounds, or to a NULL pointer
  otherwise. Returns `true` it was within bounds, returns `false`
  otherwise.
*/
RED_DEF boolean redcom_array_iterator_peek_forward_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, size_t count, RedcomElement *result) REDCOM_NONNULL_THREE(1, 3, 5);

#define redcom_array_iterator_peek_forward(array, count, result)        \
  redcom_array_iterator_peek_forward_function((array), sizeof *(array)->first, &(array)->iterator, (count), (result))

/*
  Sets `result` to the element right before the `iterator` index if it
  is within bounds, or to a NULL pointer otherwise. Returns `true` it
  was within bounds, returns `false` otherwise.
*/
RED_DEF boolean redcom_array_iterator_peek_prev_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, RedcomElement *result) REDCOM_NONNULL_THREE(1, 3, 4);

#define redcom_array_iterator_peek_prev(array, result)                  \
  redcom_array_iterator_peek_prev_function((array), sizeof *(array)->first, &(array)->iterator, (result))

/*
  Returns the pointer `array` holds to the dynamic array.
*/
RED_DEF RedcomElement *redcom_array_get_array(const RedcomArray *array) REDCOM_PURE REDCOM_NONNULL_ONE(1);

/*
  Returns `count` in `array` - how many elements are currently in use.
*/
RED_DEF size_t redcom_array_get_count(const RedcomArray *array) REDCOM_PURE REDCOM_NONNULL_ONE(1);

/*
  Returns `count` in `array` times `element_size` in `array` - how
  many bytes are currently in use.
*/
RED_DEF size_t redcom_array_get_count_in_bytes_function(const RedcomArray *array, size_t element_size) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_array_get_count_in_bytes(array)  \
  redcom_array_get_count_in_bytes_function((array), sizeof *(array)->first)

/*
  Returns `reserved` in `array` - how big of an array has been
  allocated.
*/
RED_DEF size_t redcom_array_get_reserved(const RedcomArray *array) REDCOM_PURE REDCOM_NONNULL_ONE(1);

/*
  Returns `reserved` in `array` times `element_size` in `array` - how
  many bytes have been allocated.
*/
RED_DEF size_t redcom_array_get_reserved_in_bytes_function(const RedcomArray *array, size_t element_size) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_array_get_reserved_in_bytes(array)  \
  redcom_array_get_reserved_in_bytes_function((array), sizeof *(array)->first)

/*
  Returns the current `iterator` index of `array`.

  NOTE: there's no guarantee that `iterator` isn't NULL.
*/
RED_DEF size_t redcom_array_get_iterator_index_function(const RedcomArray *array, size_t element_size, const RedcomElement *iterator) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_array_get_iterator_index(array)                          \
  redcom_array_get_iterator_index_function((array), sizeof *(array)->first, &(array)->iterator)

/*
  Returns a pointer the the element at `index` in `array`. No bounds
  checking.
*/
RED_DEF RedcomElement *redcom_array_get_element_at_index_function(const RedcomArray *array, size_t element_size, size_t index) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_array_get_element_at_index(array, index) \
  (array)->first + (index)

/*
  Returns a pointer the the element at index `iterator` in `array`. No
  bounds checking.
*/
RED_DEF RedcomElement *redcom_array_get_iterator_element_function(const RedcomArray *array, size_t offset_of_iterator) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_array_get_iterator_element(array) (array)->iterator

/*
  Reads file at `path` into `array`. Returns `true` if no error has
  been encountered, returns `false` otherwise.

  NOTE: this function uses malloc for `array->first`, meaning it leaks
  any memory it may have held beforehand. Remember to free before
  calling this function if `array` pointed at actual memory.

  Intended to be used through the macro `redcom_array_read_from_file`.
*/
RED_DEF boolean redcom_array_read_from_file_function(RedcomArray *array, size_t element_size, const char *path, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 3, 4);

#define redcom_array_read_from_file(array, path)                        \
  redcom_array_read_from_file_function((array), sizeof *(array)->first, (path), __FILE__, __LINE__)

#define redcom_string_read_from_file(string, path)                      \
  redcom_array_read_from_file_function((string), sizeof *(string)->first, (path), __FILE__, __LINE__)

/*
  Writes the contents of `array` to file at `path`. Returns `true` if
  no error has been encountered, returns `false` otherwise.

  Intended to be used through the macro `redcom_array_write_to_file`.
*/
RED_DEF boolean redcom_array_write_to_file_function(const RedcomArray *array, size_t element_size, const char *path, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 3, 4);

#define redcom_array_write_to_file(array, path) \
  redcom_array_write_to_file_function((array), sizeof *(array)->first, (path), __FILE__, __LINE__)

#define redcom_string_write_to_file(string, path) \
  redcom_array_write_to_file_function((string), sizeof *(string)->first, (path), __FILE__, __LINE__)

/*
  Inserts `length / destination->element_size` elements into
  `destination`, copying these elements from `soruce`.

  Intended to be used through the macros
  `redcom_array_insert_sized_memory` for generic dynamic arrays
  (RedcomArray-like), `redcom_string_insert_cstring_sized` for a
  RedcomString-like type, and `redcom_string_insert_null_terminator`.
*/
RED_DEF void redcom_array_insert_memory_sized_function(RedcomArray *destination, size_t element_size, const RedcomElement *source, size_t length, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 3, 5);

#define redcom_array_insert_sized_memory(destination, source, length)         \
  redcom_array_insert_memory_sized_function((destination), sizeof *(destination)->first, (source), (length), __FILE__, __LINE__)

#define redcom_string_insert_cstring_sized(destination, source, length)  \
  redcom_array_insert_memory_sized_function((destination), sizeof *(destination)->first, (source), (length), __FILE__, __LINE__)

#define redcom_string_insert_null_terminator(string)                    \
  redcom_array_insert_memory_sized_function((string), sizeof *(string)->first, "\0", 1, __FILE__, __LINE__)

/*
  Inserts elements from `source` into `destination`.

  Intended to be used through the macros `redcom_array_insert_view`
  for generic array views (RedcomArray-like) and
  `redcom_string_insert_string` for a RedcomString-like type.
*/
RED_DEF void redcom_array_insert_array_function(RedcomArray *destination, size_t destination_element_size, const RedcomArray *source, size_t source_element_size, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 3, 5);

#define redcom_array_insert_array(destination, source)                   \
  redcom_array_insert_array_function((destination), sizeof *(destination)->first, (source), sizeof *(source)->first, __FILE__, __LINE__)

#define redcom_string_insert_string(destination, source)                \
  redcom_array_insert_array_function((destination), sizeof *(destination)->first, (source), sizeof *(source)->first, __FILE__, __LINE__)

/*
  Inserts however many elements fit in `source` into
  `destination`. The amount of elements should be the bytes occupied
  by `source` divided by the `element_size` of `destination`.

  Intended to be used through the macros `redcom_array_insert_memory`
  for generic array views (RedcomArray-like) and
  `redcom_string_insert_cstring_unsized`for a RedcomString-like type.
*/
RED_DEF void redcom_array_insert_memory_unsized_function(RedcomArray *destination, size_t destination_element_size, const RedcomElement *source, size_t source_element_size, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 3, 5);

#define redcom_array_insert_memory(destination, source, source_element_size) \
  redcom_array_insert_memory_unsized_function((destination), sizeof *(destination)->first, (source), (source_element_size), __FILE__, __LINE__)

#define redcom_string_insert_cstring_unsized(destination, source)       \
  redcom_array_insert_memory_unsized_function((destination), sizeof *(destination)->first, (source), sizeof *(source), __FILE__, __LINE__)

/*
  Inserts a string representation of a number, in correct order, into
  an array, as though it were a RedcomString-like array.

  This is implemented in terms of an array, since the string section
  of the code is mixed with the arrays, but this is meant to be,
  largely, used through the macro `redcom_string_insert_number`,
  though even for non-RedcomString usage, it is intended to be used
  through the macro `redcom_array_insert_number` rather than the
  function itself, as it uses __FILE__ and __LINE__ for you.
*/
RED_DEF void redcom_array_insert_number_function(RedcomArray *array, size_t element_size, u64 number, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_array_insert_number(array, number)                       \
  redcom_array_insert_number_function((array), sizeof *(array)->first, (number), __FILE__, __LINE__)

#define redcom_string_insert_number(string, number)                     \
  redcom_array_insert_number_function((string), sizeof *(string)->first, (number), __FILE__, __LINE__)

/*
  Compares the dynamic array in `array` with `start` up to
  `length`. Returns `true` if `array` starts with `start`, returns
  `false` otherwise.

  For RedcomString-like arrays, checked with sized cstrings, the macro
  `redcom_string_starts_with_cstring_sized` should be useful.
*/
RED_DEF boolean redcom_array_starts_with_memory_sized(const RedcomArray *array, size_t element_size, const RedcomElement *start, size_t length) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_string_starts_with_cstring_sized(string, start, length) redcom_array_starts_with_memory_sized((string), sizeof *(string)->first, (start), (length))

/*
  Compares the dynamic array in `array` with `start` up to the length
  of `start` as a null-terminated cstring. Returns `true` if `array`
  starts with `start`, returns `false` otherwise.

  For RedcomString-like arrays, checked with unsized cstrings, the
  macro `redcom_string_starts_with_cstring_unsized` should be useful.
*/
RED_DEF boolean redcom_array_starts_with_memory_unsized(const RedcomArray *array, size_t element_size, const char *start) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_string_starts_with_cstring_unsized(string, start) redcom_array_starts_with_memory_unsized((string), sizeof *(string)->first, (start))

/*
  Compares the dynamic array in `array` with the dynamic array in
  `start`. Returns `true` if `array` starts with `start`, returns
  `false` otherwise.

  For RedcomString-like arrays, checked with other RedcomString-like
  arrays, the macro `redcom_string_starts_with_string` should be
  useful.
*/
RED_DEF boolean redcom_array_starts_with_array(const RedcomArray *array, size_t element_size, const RedcomArray *start) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_string_starts_with_string(string, start) redcom_array_starts_with_array((string), sizeof *(string)->first, (start))

/*
  Attempts to decrement `count` in `array` and to advance `first` in
  `array` one element forward. Returns `true` if that has been
  successful, returns `false` otherwise.

  For RedcomString-like arrays, the macro `redcom_string_cut_once`
  should be useful.
*/
RED_DEF boolean redcom_array_cut_once_function(RedcomArray *array, size_t element_size) REDCOM_NONNULL_ONE(1);

#define redcom_array_cut_once(array)                                    \
  redcom_array_cut_once_function((array), sizeof *(array)->first)

#define redcom_string_cut_once(string)                                  \
  redcom_array_cut_once_function((string), sizeof *(string)->first)

/*
  Attempts to subtract `count` from `count` in `array` and to advance
  `first` in `array` by `count` elements forward. Returns `true` if
  that has been successful, returns `false` otherwise.

  For RedcomString-like arrays, the macro `redcom_string_cut` should
  be useful.
*/
RED_DEF boolean redcom_array_cut_function(RedcomArray *array, size_t element_size, size_t count) REDCOM_NONNULL_ONE(1);

#define redcom_array_cut(array, count)                                  \
  redcom_array_cut_function((array), sizeof *(array)->first, (count))

#define redcom_string_cut(string, count)                                \
  redcom_array_cut_function((string), sizeof *(string)->first, (count))

/*
  Checks if `length` bytes of `memory` are found inside
  `array`. Returns the position in which `memory` starts in `array` if
  it is found, returns `count` otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_index_of_cstring_sized` should be useful.
*/
RED_DEF size_t redcom_array_index_of_memory_sized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory, size_t length) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_index_of_memory_sized(array, memory, length)       \
  redcom_array_index_of_memory_sized_function((array), sizeof *(array)->first, (memory), (length))

#define redcom_string_index_of_cstring_sized(string, cstring, length)   \
  redcom_array_index_of_memory_sized_function((string), sizeof *(string)->first, (cstring), (length))

/*
  Checks if `memory` is found inside `array`, calculating the length
  of `memory` by assuming it is null-terminated cstring. Returns the
  position in which `memory` starts in `array` if it is found, returns
  `count` otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_index_of_cstring_unsized` should be useful.
*/
RED_DEF size_t redcom_array_index_of_memory_unsized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_index_of_memory_unsized(array, memory)             \
  redcom_array_index_of_memory_unsized_function((array), sizeof *(array)->first, (memory))

#define redcom_string_index_of_cstring_unsized(string, cstring)         \
  redcom_array_index_of_memory_unsized_function((string), sizeof *(string)->first, (cstring))

/*
  Checks if `array2` is found inside `array1`. Returns the position in
  which `array1` starts in `array2` if it is found, returns `count` of
  `array1` otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_index_of_string` should be useful.
*/
RED_DEF size_t redcom_array_index_of_array_function(const RedcomArray *array1, size_t element_size1, const RedcomArray *array2, size_t element_size2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_index_of_array(array1, array2)                     \
  redcom_array_index_of_array_function((array1), sizeof *(array1)->first, (array2), sizeof *(array2)->first)

#define redcom_string_index_of_string(string1, string2)                 \
  redcom_array_index_of_array_function((string1), sizeof *(string1)->first, (string2), sizeof *(string2)->first)

/*
  Returns `true` if `length` bytes of `memory` are found inside
  `array`, returns `false otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_contains_cstring_sized` should be useful.
*/
RED_DEF boolean redcom_array_contains_memory_sized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory, size_t length) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_contains_memory_sized(array, memory, length)       \
  redcom_array_contains_memory_sized_function((array), sizeof *(array)->first, (memory), (length))

#define redcom_string_contains_cstring_sized(string, cstring, length)   \
  redcom_array_contains_memory_sized_function((string), sizeof *(string)->first, (cstring), (length))

/*
  Returns `true` if `memory` is found inside `array`, calculating the
  length of `memory` by assuming it is a null-terminated cstring,
  returns `false` otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_contains_cstring_unsized` should be useful.
*/
RED_DEF boolean redcom_array_contains_memory_unsized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_contains_memory_unsized(array, memory)             \
  redcom_array_contains_memory_unsized_function((array), sizeof *(array)->first, (memory))

#define redcom_string_contains_cstring_unsized(string, cstring)         \
  redcom_array_contains_memory_unsized_function((string), sizeof *(string)->first, (cstring))

/*
  Returns `true` if `array2` is found inside `array1`, returns `false`
  otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_contains_string` should be useful.
*/
RED_DEF boolean redcom_array_contains_array_function(const RedcomArray *array1, size_t element_size1, const RedcomArray *array2, size_t element_size2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_contains_array(array1, array2)                     \
  redcom_array_contains_array_function((array1), sizeof *(array1)->first, (array2), sizeof *(array2)->first)

#define redcom_string_contains_string(string1, string2)                 \
  redcom_array_contains_array_function((string1), sizeof *(string1)->first, (string2), sizeof *(string2)->first)

/*
  Returns `true` if `array1` equals `array2`, returns `false`
  otherwise.

  For RedcomString-like arrays, the macro
  `redcom_string_equals_string` should be useful.
*/
RED_DEF boolean redcom_array_equals_array_function(const RedcomArray *array1, size_t element_size1, const RedcomArray *array2, size_t element_size2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 3);

#define redcom_array_equals_array(array1, array2)                       \
  redcom_array_equals_array_function((array1), sizeof *(array1)->first, (array2), sizeof *(array2)->first)

#define redcom_string_equals_string(string1, string2)                   \
  redcom_array_equals_array_function((string1), sizeof *(string1)->first, (string2), sizeof *(string2)->first)

/*
  Replaces `find` with `replace` if `find` is found in `array`. Both
  `find` and `repalce` are sized.

  Intended to be used through the macro
  `redcom_array_replace_memory_sized_with_memory_sized`.
*/
RED_DEF void redcom_array_replace_memory_sized_with_memory_sized_function(RedcomArray *array, size_t element_size, const void *find, size_t find_length, const void *replace, size_t replace_length, const char *file, unsigned int line) REDCOM_NONNULL_FOUR(1, 3, 5, 7);

#define redcom_array_replace_memory_sized_with_memory_sized(array, find, find_length, replace, replace_length) \
  redcom_array_replace_memory_sized_with_memory_sized_function((array), sizeof *(array)->first, (find), (find_length), (replace), (replace_length), __FILE__, __LINE__)

#define redcom_string_replace_cstring_sized_with_cstring_sized(string, find, find_length, replace, replace_length) \
  redcom_array_replace_memory_sized_with_memory_sized_function((string), sizeof *(string)->first, (find), (find_length), (replace), (replace_length), __FILE__, __LINE__)

/*
  Replaces `find` with `replace` if `find` is found in `array`. Only
  `find` is sized, while `replace` gets its size calculated by
  assuming it is a null-terminated cstring.

  Intended to be used through the macro
  `redcom_array_replace_memory_sized_with_memory_unsized`.
*/
RED_DEF void redcom_array_replace_memory_sized_with_memory_unsized_function(RedcomArray *array, size_t element_size, const void *find, size_t find_length, const void *replace, const char *file, unsigned int line) REDCOM_NONNULL_FOUR(1, 3, 5, 6);

#define redcom_array_replace_memory_sized_with_memory_unsized(array, find, find_length, replace) \
  redcom_array_replace_memory_sized_with_memory_sized_function((array), sizeof *(array)->first, (find), (find_length), (replace), __FILE__, __LINE__)

#define redcom_string_replace_cstring_sized_with_cstring_unsized(string, find, find_length, replace) \
  redcom_array_replace_memory_sized_with_memory_sized_function((string), sizeof *(string)->first, (find), (find_length), (replace), __FILE__, __LINE__)

/*
  Replaces `find` with `replace` if `find` is found in `array`. Only
  `replace` is sized, while `find` gets its size calculated by
  assuming it is a null-terminated cstring.

  Intended to be used through the macro
  `redcom_array_replace_memory_unsized_with_memory_sized`.
*/
RED_DEF void redcom_array_replace_memory_unsized_with_memory_sized_function(RedcomArray *array, size_t element_size, const void *find, const void *replace, size_t replace_length, const char *file, unsigned int line) REDCOM_NONNULL_FOUR(1, 3, 4, 6);

#define redcom_array_replace_memory_unsized_with_memory_sized(array, find, replace, replace_length) \
  redcom_array_replace_memory_unsized_with_memory_sized_function((array), sizeof *(array)->first, (find), (replace), (replace_length), __FILE__, __LINE__)

#define redcom_string_replace_cstring_unsized_with_cstring_sized(string, find, replace, replace_length) \
  redcom_array_replace_memory_unsized_with_memory_sized_function((string), sizeof *(string)->first, (find), (replace), (replace_length), __FILE__, __LINE__)

/*
  Replaces `find` with `replace` if `find` is found in
  `array`. Neither `find` nor `replace` are sized, with both having
  their sizes calculated by assuming they are null-terminated
  cstrings.

  Intended to be used through the macro
  `redcom_array_replace_memory_unsized_with_memory_unsized`.
*/
RED_DEF void redcom_array_replace_memory_unsized_with_memory_unsized_function(RedcomArray *array, size_t element_size, const void *find, const void *replace, const char *file, unsigned int line) REDCOM_NONNULL_FOUR(1, 3, 4, 5);

#define redcom_array_replace_memory_unsized_with_memory_unsized(array, find, replace) \
  redcom_array_replace_memory_unsized_with_memory_unsized_function((array), sizeof *(array)->first, (find), (replace), __FILE__, __LINE__)

#define redcom_string_replace_cstring_unsized_with_cstring_unsized(string, find, replace) \
  redcom_array_replace_memory_unsized_with_memory_unsized_function((string), sizeof *(string)->first, (find), (replace), __FILE__, __LINE__)

/*
  Replaces `find` with `replace` if `find` is found in `array`.

  Intended to be used through the macro
  `redcom_array_replace_array_with_array`.
*/
RED_DEF void redcom_array_replace_array_with_array_function(RedcomArray *array, size_t element_size, const RedcomArray *find, size_t find_element_size, const RedcomArray *replace, size_t replace_element_size, const char *file, unsigned int line) REDCOM_NONNULL_FOUR(1, 3, 5, 7);

#define redcom_array_replace_array_with_array(array, find, replace) \
  redcom_array_replace_array_with_array_function((array), sizeof *(array)->first, (find), sizeof *(find)->first, (replace), sizeof *(replace)->first, __FILE__, __LINE__)

#define redcom_string_replace_string_with_string(string, find, replace) \
  redcom_array_replace_array_with_array_function((string), sizeof *(string)->first, (find), sizeof *(find)->first, (replace), sizeof *(replace)->first, __FILE__, __LINE__)

/*
  ############################################################
  ################# BUILD SYSTEM OPERATIONS ##################
  ############################################################
*/

/*
  Checks for an indication that `program_path` needs to be
  recompiled. Returns `true` if `source_path` has been modified more
  recently than `program_path`, or if `progrma_path` doesn't exist,
  returns `false` otherwise.
*/
RED_DEF boolean redcom_program_needs_rebuild(const char *program_path, const char *source_path) REDCOM_NONNULL_TWO(1, 2);

/*
  Checks for an indication that `program_path` needs to be
  recompiled. Returns `true` if, for any of `source_path` in
  `sources_path` (no more than `sources_count` looked at), it has been
  modified more recently than `program_path`, or if `program_path`
  doesn't exist, returns `false` otherwise.
*/
RED_DEF boolean redcom_program_needs_rebuild_multiple_sources(const char *program_path, const char **sources_paths, size_t sources_count) REDCOM_NONNULL_TWO(1, 2);

/*
  Wraps around `stat()` for getting most recent modification time of
  `path`, primarily meant for internal use - for example, in
  `redcom_program_needs_rebuild_multiple_sources` - but could be used
  elsewhere.

  TODO: modify this to not be tied to `statbuf`.
*/
RED_DEF boolean redcom_file_get_time(const char *path, struct stat *statbuf) REDCOM_NONNULL_TWO(1, 2);

/*
  ############################################################
  ##################### FLAG OPERATIONS ######################
  ############################################################
*/

/*
  Allocates a RedcomFlag in `flags`.

  Intended to be used through the macro `redcom_flag_alloc_in_flags`.

  TODO: add support for more flag types.
*/
RED_DEF void redcom_flag_alloc_in_flags_function(RedcomFlagsGeneric *flags, size_t element_size, const char *name_short, const char *name_long, const char *description, RedcomFlagType flag_type, RedcomFlagValue default_value, const char *file, unsigned int line) REDCOM_NONNULL_FIVE(1, 3, 4, 5, 8);

#define redcom_flag_alloc_in_flags(flags, name_short, name_long, description, flag_type, default_value) \
  redcom_flag_alloc_in_flags_function((flags), sizeof *(flags)->first, (name_short), (name_long), (description), (flag_type), (default_value), __FILE__, __LINE__)

RED_DEF void redcom_flag_alloc_mandatory_in_flags_function(RedcomFlagsGeneric *flags, size_t element_size, const char *name_short, const char *name_long, const char *description, RedcomFlagType flag_type, RedcomFlagValue default_value, const char *file, unsigned int line) REDCOM_NONNULL_FIVE(1, 3, 4, 5, 8);

#define redcom_flag_alloc_mandatory_in_flags(flags, name_short, name_long, description, flag_type, default_value) \
  redcom_flag_alloc_mandatory_in_flags_function((flags), sizeof *(flags)->first, (name_short), (name_long), (description), (flag_type), (default_value), __FILE__, __LINE__)

/*
  Returns a pointer to `RedcomFlag` at `index` in `flags`.
*/
RED_DEF RedcomFlag *redcom_flags_get_flag_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index) REDCOM_PURE REDCOM_NONNULL_ONE(1);

#define redcom_flags_get_flag_at_index(flags, index)                    \
  redcom_flags_get_flag_at_index_function((flags), sizeof *(flags)->first, (index))

/* TODO: add support for more flag types. */

REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_FLAG_TYPE_COUNT == 3, "Supported flag type count has changed. Update relevant structs and functions accordingly.");

/*
  Returns the flag value of `flag` at `index` in `flags`, as
  `boolean`. It asserts the `flag` is a `boolean` flag, so checking
  independently isn't necessary.

  Intended to be used through the macro `redcom_flags_get_flag_bool_at_index`.
*/
RED_DEF boolean redcom_flags_get_flag_bool_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index, const char *file, unsigned int line) REDCOM_PURE REDCOM_NONNULL_TWO(1, 4);

/*
  Returns the flag value of `flag` at `index` in `flags`, as a
  `u64`. It asserts the `flag` is a `u64` flag, so checking
  independently isn't necessary.

  Intended to be used through the macro `redcom_flags_get_flag_number_at_index`.
*/
RED_DEF u64 redcom_flags_get_flag_number_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index, const char *file, unsigned int line) REDCOM_PURE REDCOM_NONNULL_TWO(1, 4);

/*
  Returns the flag value of `flag` at `index` in `flags`, as a
  `cstring`. It asserts the `flag` is a `cstring` flag, so checking
  independently isn't necessary.

  Intended to be used through the macro `redcom_flags_get_flag_cstring_at_index`.
*/
RED_DEF const char *redcom_flags_get_flag_cstring_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index, const char *file, unsigned int line) REDCOM_PURE REDCOM_NONNULL_TWO(1, 4);

#define redcom_flags_get_flag_bool_at_index(flags, index)       \
  redcom_flags_get_flag_bool_at_index_function((flags), sizeof *(flags)->first, (index), __FILE__, __LINE__)

#define redcom_flags_get_flag_number_at_index(flags, index)     \
  redcom_flags_get_flag_number_at_index_function((flags), sizeof *(flags)->first, (index), __FILE__, __LINE__)

#define redcom_flags_get_flag_cstring_at_index(flags, index)     \
  redcom_flags_get_flag_cstring_at_index_function((flags), sizeof *(flags)->first, (index), __FILE__, __LINE__)

/*
  Parses `arg` as an unsigned 64-bit number, `result`. Returns `true`
  if it was successful, returns `false` otherwise.
*/
RED_DEF boolean redcom_parse_numeric_argument(const char *arg, u64 *result) REDCOM_NONNULL_TWO(1, 2);

/*
  Parses arguments through `args` to modify `flags` for handling
  commandline arguments.

  Intended to be used through the macro `redcom_flags_parse`.
*/
RED_DEF boolean redcom_flags_parse_function(RedcomArgsGeneric *args, size_t element_size, RedcomElement *iterator, RedcomFlagsGeneric *flags, size_t flags_element_size, const char *file, unsigned int line) REDCOM_NONNULL_THREE(1, 4, 6);

#define redcom_flags_parse(args, flags)                                 \
  redcom_flags_parse_function(args, sizeof *(args)->first, &redcom_array_get_iterator_element(args), (flags), sizeof *(flags)->first, __FILE__, __LINE__)

RED_DEF boolean redcom_flags_check_for_mandatory_flags_function(const RedcomFlagsGeneric *flags, size_t element_size, boolean log_errors) REDCOM_NONNULL_ONE(1);

#define redcom_flags_check_for_mandatory_flags(flags, log_errors)       \
  redcom_flags_check_for_mandatory_flags_function((flags), sizeof *(flags)->first, (log_errors))

/*
  Returns a comfortable padding for printing flags when necessary to
  print usage. Intended for internal usage.
*/
RED_DEF size_t redcom_max_pad_from_max_length(size_t max_length) REDCOM_CONST;

/*
  Prints usage to `output_file` in the following format:

  ```
  Usage: `program_name` [FLAGS]

  FLAGS:
  `name_short` [...padding...] | `name_long` [...padding...] :
      `description`
      Default value: `default_value`.
      Mandatory: `mandatory`.
  ```

  Every flag is printed similarly.

  Intended to be used through the macro `redcom_print_usage`.

  TODO: add support for more flag types.
*/
RED_DEF void redcom_print_usage_function(FILE *output_file, const char *program_name, const RedcomFlagsGeneric *flags, size_t element_size, const char *file, unsigned int line) REDCOM_NONNULL_FOUR(1, 2, 3, 5);

#define redcom_print_usage(output_file, program_name, flags)            \
  redcom_print_usage_function((output_file), (program_name), (flags), sizeof *(flags)->first, __FILE__, __LINE__)

/*
  ############################################################
  ##################### ARENA OPERATIONS #####################
  ############################################################
*/

/*
  Inserts a region with at least `reserve` bytes reserved into
  `arena`.
*/
RED_DEF void redcom_arena_insert_region_function(RedcomArenaGeneric *arena, size_t element_size, size_t reserve, const char *file, unsigned int line) REDCOM_NONNULL_TWO(1, 4);

#define redcom_arena_insert_region(arena, reserve)                      \
  redcom_arena_insert_region_function((arena), sizeof *(arena)->first, (reserve), __FILE__, __LINE__)

/*
  Reserves memory in `region` and returns a pointer to it. Asserts
  necessary conditions to avoid errors.
*/
RED_DEF RedcomElement *redcom_region_alloc_function(RedcomRegionGeneric *region, size_t reserve, const char *file, unsigned int line) REDCOM_RETURNS_NONNULL REDCOM_NONNULL_TWO(1, 3);

#define redcom_region_alloc(region, reserve)                            \
  redcom_region_alloc_function((region), (reserve), __FILE__, __LINE__)

/*
  Allocates `reserve` bytes through `arena` and returns a pointer to
  the reserved memory.

  Intended to be used through the macro `redcom_arena_alloc`.
*/
RED_DEF RedcomElement *redcom_arena_alloc_function(RedcomArenaGeneric *arena, size_t element_size, size_t reserve, const char *file, unsigned int line) REDCOM_RETURNS_NONNULL REDCOM_NONNULL_TWO(1, 4);

#define redcom_arena_alloc(arena, reserve)                              \
  redcom_arena_alloc_function((arena), sizeof *(arena)->first, (reserve), __FILE__, __LINE__)

/*
  Frees every memory region in `arean`, then frees `arena` itself.
*/
RED_DEF void redcom_arena_free_function(RedcomArenaGeneric *arena, size_t element_size);

#define redcom_arena_free(arena)                                \
  redcom_arena_free_function((arena), sizeof *(arena)->first)

/*
  ############################################################
  ################## TEMPORARY BUFFER AREA ###################
  ############################################################
*/

#ifndef REDCOM_TEMPORARY_BUFFER_SIZE
#define REDCOM_TEMPORARY_BUFFER_SIZE 1024*16
#endif /* REDCOM_TEMPORARY_BUFFER_SIZE */

RED_VAR char redcom_temporary_buffer[REDCOM_TEMPORARY_BUFFER_SIZE];
RED_VAR size_t redcom_temporary_buffer_cursor;

/*
  ############################################################
  ############### TEMPORARY BUFFER OPREATIONS ################
  ############################################################
*/

RED_DEF const char *redcom_temporary_format_function(const char *file, unsigned int line, const char *format, ...) REDCOM_FORMAT(3, 4) REDCOM_RETURNS_NONNULL;
RED_DEF size_t redcom_temporary_buffer_cursor_get(void) REDCOM_PURE;
RED_DEF void redcom_temporary_buffer_cursor_set(size_t cursor);

#if REDCOM_STDC >= 199901

#define redcom_temporary_format(format, ...)                            \
  redcom_temporary_format_function(__FILE__, __LINE__, (format), __VA_ARGS__)

#endif /* REDCOM_STDC >= 199901 */

/*
  ############################################################
  ############### STANDARD LIBRARY REPLACEMENT ###############
  ############################################################
*/

/*
  TODO: documentation
*/
RED_DEF int redcom_fseek(FILE *stream, RedcomFileSize offset, int origin) REDCOM_NONNULL_ONE(1);

/*
  TODO: documentation
*/
RED_DEF RedcomFileSize redcom_ftell(FILE *stream) REDCOM_NONNULL_ONE(1);

/*
  TODO: documentation
*/
RED_DEF void redcom_abort_format(const char *format, ...) REDCOM_NORETURN REDCOM_NONNULL_ONE(1) REDCOM_FORMAT(1, 2);

/*
  TODO: documentation
*/
RED_DEF void redcom_abort_format_va_list(const char *format, va_list format_arguments) REDCOM_NORETURN REDCOM_NONNULL_ONE(1) REDCOM_FORMAT(1, 0);

/*
  Asserts `condition`, and do nothing if it's `true`. Otherwise,
  reports `message` in the format "FILE:LINE: MESSAGE\n".

  Intended to be used through the macro `redcom_assert`.
*/
RED_DEF void redcom_assert_function(boolean condition, const char *file, unsigned int line, const char *message) REDCOM_NONNULL_TWO(2, 4);

#define redcom_assert(condition, message)                               \
  redcom_assert_function((condition), __FILE__, __LINE__, (message))

/*
  TODO: documentation
*/
RED_DEF void redcom_assert_format_function(boolean condition, const char *file, unsigned int line, const char *message, ...) REDCOM_NONNULL_TWO(2, 4) REDCOM_FORMAT(4, 5);

#if REDCOM_STDC >= 199901

#define redcom_assert_format(condition, message, ...)                   \
  redcom_assert_format_function((condition), __FILE__, __LINE__, (message), __VA_ARGS__)

#endif /* REDCOM_STDC >= 199901 */

/*
  TODO: documentation
*/
RED_DEF void redcom_assert_format_va_list_function(boolean condition, const char *file, unsigned int line, const char *message, va_list format_arguments) REDCOM_NONNULL_TWO(2, 4) REDCOM_FORMAT(4, 0);

/*
  Asserts `condition`, and do nothing if it's `true`. Otherwise,
  reports `message` and reports the origins of an assumed callee, in
  the following format:

  "FILE:LINE: MESSAGE\n"
  "ORIGIN_FILE:ORIGIN_LINE: Called from here."

  Intended for internal usage in Redcom.

  Intended to be used through the macro `redcom_assert_from`.
*/
RED_DEF void redcom_assert_from_function(boolean condition, const char *file, unsigned int line, const char *origin_file, unsigned int origin_line, const char *message) REDCOM_NONNULL_THREE(2, 4, 6);

#define redcom_assert_from(condition, origin_file, origin_line, message) \
  redcom_assert_from_function((condition), __FILE__, __LINE__, (origin_file), (origin_line), (message))

/*
  Asserts unreachability, reporting an error in the following format:
  "FILE:LINE: Unreachable.\n".

  Intended to be used through the macro `redcom_unreachable`.
*/
/* TODO: support some macro for optionally replacing this with some
   builtin unreachable from various compilers for better
   optimizations. */
RED_DEF void redcom_unreachable_function(const char *file, unsigned int line) REDCOM_NORETURN REDCOM_NONNULL_ONE(1);

#define redcom_unreachable()                            \
  redcom_unreachable_function(__FILE__, __LINE__)

/*
  Asserts unreachability reporting an error the origins of an assumed
  callee, in the following format:

  "FILE:LINE: Unreachable.\n"
  "ORIGIN_FILE:ORIGIN_LINE: Called from here."

  Intended for internal usage in Redcom.

  Intended to be used through the macro `redcom_unreachable_from`.
*/
/* TODO: support some macro for optionally replacing this with some
   builtin unreachable from various compilers for better
   optimizations. */
RED_DEF void redcom_unreachable_from_function(const char *file, unsigned int line, const char *origin_file, unsigned int origin_line) REDCOM_NORETURN REDCOM_NONNULL_TWO(1, 3);

#define redcom_unreachable_from(origin_file, origin_line)                    \
  redcom_unreachable_from_function(__FILE__, __LINE__, (origin_file), (origin_line))

/*
  Asserts `condition` is `false` (unreachable), reporting an error in
  the following format: "FILE:LINE: Unreachable.\n".

  Intended to be used through the macro `redcom_unreachable_condition`.
*/
/* TODO: support some macro for optionally replacing this with some
   builtin unreachable from various compilers for better
   optimizations. */
RED_DEF void redcom_unreachable_condition_function(boolean condition, const char *file, unsigned int line) REDCOM_NONNULL_ONE(2);

#define redcom_unreachable_condition(condition)                         \
  redcom_unreachable_condition_function((condition), __FILE__, __LINE__)

/*
  Asserts `condition` is `false` (unreachable), reporting an error the
  origins of an assumed callee, in the following format:

  "FILE:LINE: Unreachable.\n"
  "ORIGIN_FILE:ORIGIN_LINE: Called from here."

  Intended for internal usage in Redcom.

  Intended to be used through the macro
  `redcom_condition_unreachable_from`.
*/
/* TODO: support some macro for optionally replacing this with some
   builtin unreachable from various compilers for better
   optimizations. */
RED_DEF void redcom_unreachable_condition_from_function(boolean condition, const char *file, unsigned int line, const char *origin_file, unsigned int origin_line) REDCOM_NONNULL_TWO(2, 4);

#define redcom_unreachable_condition_from(condition, origin_file, origin_line) \
  redcom_unreachable_condition_from_function((condition), __FILE__, __LINE__, (origin_file), (origin_line))

/*
  TODO: documentation
*/
RED_DEF void redcom_todo_function(const char *file, unsigned int line, const char *message) REDCOM_NORETURN REDCOM_NONNULL_TWO(1, 3);

#define redcom_todo(message)                            \
  redcom_todo_function(__FILE__, __LINE__, (message))

/*
  TODO: documentation
*/
RED_DEF void redcom_todo_format_function(const char *file, unsigned int line, const char *message, ...) REDCOM_NORETURN REDCOM_NONNULL_TWO(1, 3) REDCOM_FORMAT(3, 4);

#if REDCOM_STDC >= 199901

#define redcom_todo_format(message, ...)                   \
  redcom_todo_format_function(__FILE__, __LINE__, (message), __VA_ARGS__)

#endif /* REDCOM_STDC >= 199901 */

/*
  TODO: documentation
*/
RED_DEF int redcom_cstring_sized_print_format(char *cstring, size_t length, const char *format, ...) REDCOM_NONNULL_ONE(3) REDCOM_FORMAT(3, 4);

/*
  TODO: documentation
*/
RED_DEF int redcom_cstring_sized_print_format_va_list(char *cstring, size_t length, const char *format, va_list format_arguments) REDCOM_NONNULL_ONE(3) REDCOM_FORMAT(3, 0);

/*
  Copies `size` of `source` to `destination`.
*/
RED_DEF void redcom_cstring_copy_sized(char *destination, const char *source, size_t size) REDCOM_NONNULL_TWO(1, 2);

/*
  Copies `size` of `source` to `destination`. Accounts for overlap.
*/
RED_DEF void redcom_cstring_move_sized(char *destination, const char *source, size_t size) REDCOM_NONNULL_TWO(1, 2);

/*
  Sets `size` of `destination` to `byte`.
*/
RED_DEF void redcom_cstring_set_sized(char *destination, u8 byte, size_t size) REDCOM_NONNULL_ONE(1);

/*
  Calculates the length of `string` as a null-terminated cstring.
*/
RED_DEF size_t redcom_cstring_length(const char *string) REDCOM_PURE REDCOM_NONNULL_ONE(1);

/*
  Compares `string1` with `string2` Returns 0 if they are equal,
  returns 1 otherwise.
*/
RED_DEF int redcom_cstring_unsized_compare(const char *string1, const char *string2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Returns `true` if `string1` is byte-identical to `string2`, returns
  `false` otherwise.
*/
RED_DEF boolean redcom_cstring_unsized_equal(const char *string1, const char *string2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Compares `string1` with `string2` across `size` bytes. Returns 0 if
  they are equal, returns 1 otherwise.
*/
RED_DEF int redcom_cstring_sized_compare(const char *string1, const char *string2, size_t size) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Compares `string1` with `string2` across `size` bytes. Returns
  `true` if they are equal, returns `false` otherwise.
*/
RED_DEF boolean redcom_cstring_sized_equal(const char *string1, const char *string2, size_t size) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Copies `size` of `source` to `destination`.
*/
RED_DEF void redcom_memory_copy_sized(void *destination, const void *source, size_t size) REDCOM_NONNULL_TWO(1, 2);

/*
  Copies `size` of `source` to `destination`. Accounts for overlap.
*/
RED_DEF void redcom_memory_move_sized(void *destination, const void *source, size_t size) REDCOM_NONNULL_TWO(1, 2);

/*
  Sets `size` of `destination` to `byte`.
*/
RED_DEF void redcom_memory_set_sized(void *destination, u8 byte, size_t size) REDCOM_NONNULL_ONE(1);

/*
  Calculates the length of `memory` as a null-terminated cstring.
*/
RED_DEF size_t redcom_memory_size(const void *memory) REDCOM_PURE REDCOM_NONNULL_ONE(1);

/*
  Compares `memory1` with `memory2` Returns 0 if they are equal,
  returns 1 otherwise.
*/
RED_DEF int redcom_memory_unsized_compare(const void *memory1, const void *memory2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Returns `true` if `memory1` is byte-identical to `memory2`, returns
  `false` otherwise.
*/
RED_DEF boolean redcom_memory_unsized_equal(const void *memory1, const void *memory2) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Compares `memory1` with `memory2` across `size` bytes. Returns 0 if
  they are equal, returns 1 otherwise.
*/
RED_DEF int redcom_memory_sized_compare(const void *memory1, const void *memory2, size_t size) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Compares `memory1` with `memory2` across `size` bytes. Returns
  `true` if they are equal, returns `false` otherwise.
*/
RED_DEF boolean redcom_memory_sized_equal(const void *memory1, const void *memory2, size_t size) REDCOM_PURE REDCOM_NONNULL_TWO(1, 2);

/*
  Spreads `string` into the arguments for sized string formatting.
*/
#define redcom_string_format_argument(string)                           \
  (int) (redcom_array_get_count((string)) * sizeof *(string)->first), (const char *) redcom_array_get_array((string))

#include <immintrin.h>

typedef struct {
  u64 bytes[1024];
} RedcomBytes8192;

typedef struct {
  u64 bytes[512];
} RedcomBytes4096;

typedef struct {
  u64 bytes[256];
} RedcomBytes2048;

typedef struct {
  u64 bytes[128];
} RedcomBytes1024;

typedef struct {
  u64 bytes[64];
} RedcomBytes512;

typedef struct {
  u64 bytes[32];
} RedcomBytes256;

typedef struct {
  u64 bytes[16];
} RedcomBytes128;

typedef struct {
  u64 bytes[8];
} RedcomBytes64;

typedef struct {
  u64 bytes[4];
} RedcomBytes32;
typedef struct {
  u64 bytes[2];
} RedcomBytes16;

#ifdef __AVX512F__
typedef __v8du U64Vector8;
#else
typedef u64 U64Vector8[8];
#endif /* __AVX512F__ */

#ifdef __AVX2__
typedef __v4du U64Vector4;
#else
typedef u64 U64Vector4[4];
#endif /* __AVX2__ */

#ifdef __AVX__
typedef __v2du U64Vector2;
#else
typedef u64 U64Vector2[2];
#endif /* __AVX__ */

/*
  ############################################################
  ###################### MISCELLANEOUS #######################
  ############################################################
*/

/*
  A timer-wrapper for benchmarking.
*/
RED_DEF clock_t redcom_current_time_get(void);

/*
  Returns the difference between `(double) start` and `(double) end`,
  divided by relevant units to make them represent time in
  seconds. Useful for printing the time, but might also be useful for
  other things.
*/
RED_DEF double redcom_elapsed_time_get(clock_t start, clock_t end) REDCOM_CONST;

/*
  Prints the time between `start` and `end` in seconds, prefixed by
  `subject:` - meant for benchmarking.
*/
RED_DEF void redcom_elapsed_time_print(clock_t start, clock_t end, const char *subject);

#endif /* REDCOM_H_ */

#ifdef REDCOM_IMPLEMENTATION

/*
  ############################################################
  ##################### ARRAY OPERATIONS #####################
  ############################################################
*/

RED_DEF void redcom_array_init_from_memory_sized_function(RedcomArray *array, const RedcomElement *first, size_t count) {
  RedcomArrayViewHeader *header;
  header = array;
  REDCOM_MEMORY_SET(header, 0, sizeof *header);
  header->first = (RedcomElement *) first;
  header->count = count;
}

RED_DEF void redcom_array_init_from_memory_unsized_function(RedcomArray *array, const RedcomElement *first, size_t element_size) {
  redcom_array_init_from_memory_sized_function(array, first, REDCOM_CSTRING_LENGTH(first) / element_size);
}

RED_DEF void redcom_array_reserve_function(RedcomArray *array, size_t element_size, size_t new_reserve, const char *file, unsigned int line) {
  RedcomArrayDynamicHeader *header;
  RedcomElement *new_array;
  header = array;
  if (new_reserve > header->reserved) {
    if (header->reserved == 0) {
      header->reserved = REDCOM_ARRAY_DEFAULT_RESERVE;
    }
    while (new_reserve > header->reserved) {
      header->reserved *= 2;
    }
    new_array = realloc(header->first, header->reserved * element_size);
    if (new_array) header->first = new_array;
    redcom_assert_from(header->first != nullptr, file, line, "Array reserve allocation failed.");
    redcom_assert_from(errno != ENOMEM, file, line, "Array reserve allocation failed.");
  }
}

RED_DEF void redcom_array_reserve_exact_function(RedcomArray *array, size_t element_size, size_t new_reserve, const char *file, unsigned int line) {
  RedcomArrayDynamicHeader *header;
  RedcomElement *new_array;
  header = array;
  header->reserved = new_reserve;
  new_array = realloc(header->first, header->reserved * element_size);
  if (new_array) header->first = new_array;
  redcom_assert_from(header->first != nullptr, file, line, "Array reserve (exact) allocation failed.");
}

RED_DEF void redcom_array_insert_function(RedcomArray *array, size_t element_size, const RedcomElement *new_element, const char *file, unsigned int line) {
  RedcomArrayDynamicHeader *header;
  RedcomElement *element;
  header = array;
  redcom_array_reserve_function(header, element_size, header->count + 1, file, line);
  element = redcom_array_get_element_at_index_function(header, element_size, header->count);
  if (new_element) REDCOM_MEMORY_COPY(element, new_element, element_size);
  else REDCOM_MEMORY_SET(element, 0, element_size);
  header->count++;
}

RED_DEF void redcom_array_insert_many_function(RedcomArray *array, size_t element_size, const RedcomElement *new_elements, size_t new_elements_count, const char *file, unsigned int line) {
  RedcomArrayDynamicHeader *header;
  RedcomElement *element;
  header = array;
  redcom_array_reserve_function(header, element_size, header->count + new_elements_count, file, line);
  element = redcom_array_get_element_at_index_function(header, element_size, header->count);
  REDCOM_MEMORY_COPY(element, new_elements, new_elements_count * element_size);
  header->count += new_elements_count;
}

RED_DEF void redcom_array_insert_many_variadic(RedcomArray *array, size_t element_size, const char *file, unsigned int line, ...) {
  va_list new_elements;
  va_start(new_elements, line);
  redcom_array_insert_many_va_list(array, element_size, file, line, new_elements);
  va_end(new_elements);
}

RED_DEF void redcom_array_insert_many_va_list(RedcomArray *array, size_t element_size, const char *file, unsigned int line, va_list new_elements) {
  const RedcomElement *new_element;
  do {
    new_element = va_arg(new_elements, RedcomElement *);
    if (new_element) redcom_array_insert_function(array, element_size, &new_element, file, line);
  } while (new_element);
}

RED_DEF void redcom_array_remove_unordered_no_check_function(RedcomArray *array, size_t element_size, size_t index) {
  RedcomArrayViewHeader *header;
  header = array;
  header->count--;
  if (header->count == 0) return;
  REDCOM_MEMORY_COPY(redcom_array_get_element_at_index_function(header, element_size, index), redcom_array_get_element_at_index_function(header, element_size, header->count), element_size);
}

RED_DEF boolean redcom_array_remove_unordered_function(RedcomArray *array, size_t element_size, size_t index) {
  RedcomArrayViewHeader *header;
  header = array;
  if (index >= header->count) return false;
  header->count--;
  if (header->count == 0) return true;
  REDCOM_MEMORY_COPY(redcom_array_get_element_at_index_function(header, element_size, index), redcom_array_get_element_at_index_function(header, element_size, header->count), element_size);
  return true;
}

RED_DEF boolean redcom_array_remove_range_unordered_function(RedcomArray *array, size_t element_size, size_t start, size_t end) {
  RedcomArrayViewHeader *header;
  size_t count;
  if (end < start) return false;
  else if (end == start) return true;
  count = end - start;
  header = array;
  if (start >= header->count || end >= header->count) return false;
  header->count -= count;
  if (start == header->count) return true;
  REDCOM_MEMORY_MOVE(redcom_array_get_element_at_index_function(header, element_size, start), redcom_array_get_element_at_index_function(header, element_size, header->count), count * element_size);
  return true;
}

RED_DEF boolean redcom_array_remove_many_unordered_function(RedcomArray *array, size_t element_size, size_t *indices, size_t indices_count) {
  size_t i;
  for (i = 0; i < indices_count; i++) {
    if (!redcom_array_remove_unordered_function(array, element_size, indices[i])) return false;
  }
  return true;
}

RED_DEF void redcom_array_remove_ordered_no_check_function(RedcomArray *array, size_t element_size, size_t index) {
  RedcomArrayViewHeader *header;
  header = array;
  header->count--;
  if (index == header->count) return;
  REDCOM_MEMORY_MOVE(redcom_array_get_element_at_index_function(header, element_size, index), redcom_array_get_element_at_index_function(header, element_size, index + 1), (header->count - index) * element_size);
}

RED_DEF boolean redcom_array_remove_ordered_function(RedcomArray *array, size_t element_size, size_t index) {
  RedcomArrayViewHeader *header;
  header = array;
  if (index >= header->count) return false;
  header->count--;
  if (index == header->count) return true;
  REDCOM_MEMORY_MOVE(redcom_array_get_element_at_index_function(header, element_size, index), redcom_array_get_element_at_index_function(header, element_size, index + 1), (header->count - index) * element_size);
  return true;
}

RED_DEF boolean redcom_array_remove_range_ordered_function(RedcomArray *array, size_t element_size, size_t start, size_t end) {
  RedcomArrayViewHeader *header;
  size_t count;
  if (end < start) return false;
  else if (end == start) return true;
  count = end - start;
  header = array;
  if (start >= header->count || end >= header->count) return false;
  header->count -= count;
  if (start == header->count) return true;
  count = header->count - start;
  REDCOM_MEMORY_MOVE(redcom_array_get_element_at_index_function(header, element_size, start), redcom_array_get_element_at_index_function(header, element_size, end), count * element_size);
  return true;
}

RED_DEF boolean redcom_array_remove_many_ordered_function(RedcomArray *array, size_t element_size, size_t *indices, size_t indices_count) {
  size_t i;
  for (i = 0; i < indices_count; i++) {
    if (!redcom_array_remove_ordered_function(array, element_size, indices[i])) return false;
  }
  return true;
}

RED_DEF void redcom_array_string_display_function(const RedcomArray *array, size_t element_size) {
  size_t i;
  const char **element;
  for (i = 0; i < redcom_array_get_count(array); i++) {
    element = redcom_array_get_element_at_index_function(array, element_size, i);
    if (*element == nullptr) continue;
    printf("%s ", *element);
  }
  putchar('\n');
}

/*
  ############################################################
  #################### COMMAND OPERATIONS ####################
  ############################################################
*/

RED_DEF void redcom_command_insert_function(RedcomCommandGeneric *command, size_t element_size, const char *file, unsigned int line, ...) {
  va_list args;
  va_start(args, line);
  redcom_array_insert_many_va_list(command, element_size, file, line, args);
  va_end(args);
}

RED_DEF void redcom_command_display_function(const RedcomCommandGeneric *command, size_t element_size) {
  printf("[COMMAND] ");
  redcom_array_string_display_function(command, element_size);
}

#if defined(__linux__)

RED_DEF boolean redcom_command_run_function(RedcomCommandGeneric *command, size_t element_size, boolean display, const char *file, unsigned int line) {
  RedcomArrayViewHeader *header;
  boolean success;
  header = command;
  redcom_assert_from(header->first != nullptr, file, line, "Cannot run an empty command.");
  redcom_array_insert_function(command, element_size, nullptr, file, line);
  success = redcom_command_run_call_command_function(command, element_size, display, file, line);
  header->count = 0;
  return success;
}

RED_DEF boolean redcom_command_run_call_command_function(RedcomCommandGeneric *command, size_t element_size, boolean display, const char *file, unsigned int line) {
  pid_t cpid;
  int wstatus, exit_status;
  const char **args;

  if (display) redcom_command_display_function(command, element_size);

  cpid = fork();

  if (cpid < 0) {
    fprintf(stderr, "%s:%u: error: could not fork child process.\n", file, line);
    return false;
  }

  if (cpid == 0) {
    args = redcom_array_get_array(command);
    if (execvp(*args, (char *const *) args) < 0) {
      fprintf(stderr, "%s:%u: error: could not exec child process for `%s`.\n", file, line, *args);
      return false;
    }
  }

  while (true) {
    wstatus = 0;
    if (waitpid(cpid, &wstatus, 0) < 0) {
      fprintf(stderr, "%s:%u: error: could not wait on command (pid %d).\n", file, line, cpid);
      return false;
    }

    if (WIFEXITED(wstatus)) {
      exit_status = WEXITSTATUS(wstatus);

      if (exit_status != 0) {
        fprintf(stderr, "%s:%u: error: command exited with exit code %d.\n", file, line, exit_status);
        return false;
      }

      break;
    }

    if (WIFSIGNALED(wstatus)) {
      fprintf(stderr, "%s:%u: error: command process was terminated by signal %d.\n", file, line, WTERMSIG(wstatus));
      return false;
    }
  }

  return true;
}

RED_DEF boolean redcom_command_run_async_function(RedcomCommandGeneric *command, size_t element_size, RedcomProcessesGeneric *processes, size_t process_size, boolean display, const char *file, unsigned int line) {
  RedcomArrayViewHeader *header;
  boolean success;
  header = command;
  redcom_assert_from(header->first != nullptr, file, line, "Cannot run an empty command.");
  redcom_array_insert_function(command, element_size, nullptr, file, line);
  success = redcom_command_run_call_command_async_function(command, element_size, processes, process_size, display, file, line);
  header->count = 0;
  return success;
}

RED_DEF boolean redcom_command_run_call_command_async_function(RedcomCommandGeneric *command, size_t element_size, RedcomProcessesGeneric *processes, size_t process_size, boolean display, const char *file, unsigned int line) {
  pid_t cpid;
  const char **args;

  if (display) redcom_command_display_function(command, element_size);

  cpid = fork();

  if (cpid < 0) {
    fprintf(stderr, "%s:%u: error: could not fork child process.\n", file, line);
    return false;
  }

  if (cpid == 0) {
    args = redcom_array_get_array(command);
    if (execvp(*args, (char *const *) args) < 0) {
      fprintf(stderr, "%s:%u: error: could not exec child process for `%s`.\n", file, line, *args);
      return false;
    }
  }

  redcom_array_insert_function(processes, process_size, &cpid, file, line);

  return true;
}

RED_DEF boolean redcom_process_wait_function(RedcomElement *process, const char *file, unsigned int line) {
  pid_t cpid;
  int wstatus, exit_status;

  cpid = *(const pid_t *) process;

  while (true) {
    wstatus = 0;
    if (waitpid(cpid, &wstatus, 0) < 0) {
      fprintf(stderr, "%s:%u: error: could not wait on command (pid %d).\n", file, line, cpid);
      return false;
    }

    if (WIFEXITED(wstatus)) {
      exit_status = WEXITSTATUS(wstatus);

      if (exit_status != 0) {
        fprintf(stderr, "%s:%u: error: command exited with exit code %d.\n", file, line, exit_status);
        return false;
      }

      break;
    }

    if (WIFSIGNALED(wstatus)) {
      fprintf(stderr, "%s:%u: error: command process was terminated by signal %d.\n", file, line, WTERMSIG(wstatus));
      return false;
    }
  }

  return true;
}

RED_DEF boolean redcom_processes_flush_function(RedcomProcessesGeneric *processes, size_t element_size, const char *file, unsigned int line) {
  RedcomArrayViewHeader *header;
  size_t i;
  boolean success;
  header = processes;
  success = true;
  for (i = 0; i < header->count; i++) {
    success = success && redcom_process_wait_function(redcom_array_get_element_at_index_function(processes, element_size, i), file, line);
  }
  header->count = 0;
  return success;
}

#endif /* __linux__ */

/*
  ############################################################
  ##################### ARRAY OPERATIONS #####################
  ############################################################
*/

RED_DEF boolean redcom_array_iterator_to_index_function(RedcomArray *array, size_t element_size, RedcomElement *iterator, size_t index) {
  RedcomArrayViewHeader *header;
  header = array;
  if (index >= header->count) return false;
  *(RedcomElement **) iterator = redcom_array_get_element_at_index_function(array, element_size, index);
  /* *(void **) ((size_t) array + offset_of_iterator) = redcom_array_get_element_at_index_function(array, element_size, index); */
  return true;
}

RED_DEF boolean redcom_array_iterator_first_function(RedcomArray *array, size_t element_size, RedcomElement *iterator) {
  return redcom_array_iterator_to_index_function(array, element_size, iterator, 0);
}

RED_DEF boolean redcom_array_iterator_next_function(RedcomArray *array, size_t element_size, RedcomElement *iterator) {
  return redcom_array_iterator_to_index_function(array, element_size, iterator, redcom_array_get_iterator_index_function(array, element_size, iterator) + 1);
}

RED_DEF boolean redcom_array_iterator_prev_function(RedcomArray *array, size_t element_size, RedcomElement *iterator) {
  return redcom_array_iterator_to_index_function(array, element_size, iterator, redcom_array_get_iterator_index_function(array, element_size, iterator) - 1);
}

RED_DEF RedcomElement *redcom_array_iterator_peek_index_no_check_function(const RedcomArray *array, size_t element_size, size_t index) {
  if (index >= redcom_array_get_count(array)) return nullptr;
  return redcom_array_get_element_at_index_function(array, element_size, index);
}

RED_DEF RedcomElement *redcom_array_iterator_peek_next_no_check_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator) {
  return redcom_array_iterator_peek_index_no_check_function(array, element_size, redcom_array_get_iterator_index_function(array, element_size, iterator) + 1);
}

RED_DEF RedcomElement *redcom_array_iterator_peek_forward_no_check_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, size_t count) {
  return redcom_array_iterator_peek_index_no_check_function(array, element_size, redcom_array_get_iterator_index_function(array, element_size, iterator) + count);
}

RED_DEF RedcomElement *redcom_array_iterator_peek_prev_no_check_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator) {
  return redcom_array_iterator_peek_index_no_check_function(array, element_size, redcom_array_get_iterator_index_function(array, element_size, iterator) - 1);
}

RED_DEF boolean redcom_array_iterator_peek_index_function(const RedcomArray *array, size_t element_size, size_t index, RedcomElement *result) {
  *(void **) result = redcom_array_iterator_peek_index_no_check_function(array, element_size, index);
  return *(void **) result != nullptr;
}

RED_DEF boolean redcom_array_iterator_peek_next_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, RedcomElement *result) {
  return redcom_array_iterator_peek_index_function(array, element_size, redcom_array_get_iterator_index_function(array, element_size, iterator) + 1, result);
}

RED_DEF boolean redcom_array_iterator_peek_forward_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, size_t count, RedcomElement *result) {
  return redcom_array_iterator_peek_index_function(array, element_size, redcom_array_get_iterator_index_function(array, element_size, iterator) + count, result);
}

RED_DEF boolean redcom_array_iterator_peek_prev_function(const RedcomArray *array, size_t element_size, RedcomElement *iterator, RedcomElement *result) {
  return redcom_array_iterator_peek_index_function(array, element_size, redcom_array_get_iterator_index_function(array, element_size, iterator) - 1, result);
}


RED_DEF RedcomElement *redcom_array_get_array(const RedcomArray *array) {
  const RedcomArrayViewHeader *header;
  header = array;
  return header->first;
}

RED_DEF size_t redcom_array_get_count(const RedcomArray *array) {
  const RedcomArrayViewHeader *header;
  header = array;
  return header->count;
}

RED_DEF size_t redcom_array_get_count_in_bytes_function(const RedcomArray *array, size_t element_size) {
  const RedcomArrayViewHeader *header;
  header = array;
  return header->count * element_size;
}

RED_DEF size_t redcom_array_get_reserved(const RedcomArray *array) {
  const RedcomArrayDynamicHeader *header;
  header = array;
  return header->reserved;
}

RED_DEF size_t redcom_array_get_reserved_in_bytes_function(const RedcomArray *array, size_t element_size) {
  const RedcomArrayDynamicHeader *header;
  header = array;
  return header->reserved * element_size;
}

RED_DEF size_t redcom_array_get_iterator_index_function(const RedcomArray *array, size_t element_size, const RedcomElement *iterator) {
  const RedcomElement *first;
  size_t base, index_in_bytes, result, result_in_bytes;
  first = redcom_array_get_array(array);
  base = (size_t) first;
  index_in_bytes = (size_t) *(void **) iterator - base;
  result_in_bytes = index_in_bytes;
  result = result_in_bytes / element_size;
  return result;
}

RED_DEF RedcomElement *redcom_array_get_element_at_index_function(const RedcomArray *array, size_t element_size, size_t index) {
  const RedcomArrayViewHeader *header;
  size_t first, offset;
  header = array;
  first = (size_t) header->first;
  offset = index * element_size;
  return (RedcomElement *) (first + offset);
}

RED_DEF RedcomElement *redcom_array_get_iterator_element_function(const RedcomArray *array, size_t offset_of_iterator) {
  RedcomElement *iterator;
  size_t base;
  base = (size_t) array;
  iterator = (RedcomElement *) (base + offset_of_iterator);
  return *(RedcomElement **) iterator;
}

RED_DEF boolean redcom_array_read_from_file_function(RedcomArray *array, size_t element_size, const char *path, const char *file, unsigned int line) {
  RedcomArrayDynamicHeader *header;
  FILE *input_file;
  RedcomFileSize file_size;
  header = array;
  input_file = fopen(path, "rb");
  if (input_file == nullptr) {
    fprintf(stderr, "%s:%u: error: Could not open file `%s`.\n", file, line, path);
    return false;
  }

  if (redcom_fseek(input_file, 0, SEEK_END) != 0) {
    fprintf(stderr, "%s:%u: error: Could not seek to the end of file `%s`.\n", file, line, path);
    fclose(input_file);
    return false;
  }

  file_size = redcom_ftell(input_file);
  if (file_size == -1) {
    fprintf(stderr, "%s:%u: error: Could not measure size of file `%s`.\n", file, line, path);
    fclose(input_file);
    return false;
  }

  redcom_array_reserve_exact_function(header, element_size, (size_t) (file_size) / element_size, file, line);

  redcom_fseek(input_file, 0, SEEK_SET);
  if (fread(header->first, element_size, header->reserved, input_file) == 0) {
    fprintf(stderr, "%s:%u: error: Could not read file `%s`. Either was an error, or the file was empty.\n", file, line, path);
    fclose(input_file);
    return false;
  }

  header->count = header->reserved;

  fclose(input_file);
  return true;
}

RED_DEF boolean redcom_array_write_to_file_function(const RedcomArray *array, size_t element_size, const char *path, const char *file, unsigned int line) {
  const RedcomArrayViewHeader *header;
  FILE *output_file;
  header = array;
  output_file = fopen(path, "wb");
  if (output_file == nullptr) {
    fprintf(stderr, "%s:%u: error: Could not open file `%s`.\n", file, line, path);
    return false;
  }

  if (header->count == 0 || header->first == nullptr) {
    fprintf(stderr, "%s:%u: error: Invalid buffer.\n", file, line);
    fclose(output_file);
    return false;
  }

  redcom_fseek(output_file, 0, SEEK_SET);

  if (fwrite(header->first, element_size, header->count, output_file) != header->count) {
    fprintf(stderr, "%s:%u: error: Could not write to file `%s`.\n", file, line, path);
    perror("fwrite");
    fclose(output_file);
    return false;
  }

  fclose(output_file);
  return true;
}

RED_DEF void redcom_array_insert_memory_sized_function(RedcomArray *destination, size_t element_size, const RedcomElement *source, size_t length, const char *file, unsigned int line) {
  redcom_array_insert_many_function(destination, element_size, source, length / element_size, file, line);
}

RED_DEF void redcom_array_insert_array_function(RedcomArray *destination, size_t destination_element_size, const RedcomArray *source, size_t source_element_size, const char *file, unsigned int line) {
  redcom_array_insert_memory_sized_function(destination, destination_element_size, redcom_array_get_array(source), redcom_array_get_count_in_bytes_function(source, source_element_size), file, line);
}

RED_DEF void redcom_array_insert_memory_unsized_function(RedcomArray *destination, size_t destination_element_size, const RedcomElement *source, size_t source_element_size, const char *file, unsigned int line) {
  redcom_array_insert_memory_sized_function(destination, destination_element_size, source, REDCOM_CSTRING_LENGTH(source) / source_element_size, file, line);
}

RED_DEF void redcom_array_insert_number_function(RedcomArray *array, size_t element_size, u64 number, const char *file, unsigned int line) {
#define NUMBER_BUFFER_LENGTH 20
  void *buffer;
  static char buffer_default[NUMBER_BUFFER_LENGTH];
  size_t count;
  char digit, *current;
  const char *end;
  count = NUMBER_BUFFER_LENGTH;

  buffer = nullptr;

  if (element_size == 1) {
    do {
      redcom_assert_from(count > 0, file, line, "Invalid memory access.");
      digit = (char) (number % 10 + '0');
      buffer_default[--count] = digit;
      number /= 10;
    } while (number);
    redcom_array_insert_memory_sized_function(array, element_size, buffer_default + count, NUMBER_BUFFER_LENGTH - count, file, line);
    return;
  }

  buffer = malloc(NUMBER_BUFFER_LENGTH * element_size);
  redcom_assert_from(buffer != nullptr, file, line, "Failed to allocate buffer for the number.");
  current = buffer;
  current += NUMBER_BUFFER_LENGTH * element_size;
  end = current;
  do {
    redcom_assert_from((void *) current > buffer, file, line, "Invalid memory access.");
    current -= element_size;
    digit = (char) (number % 10 + '0');
    REDCOM_MEMORY_SET(current, 0, element_size);
    *current = digit;
    number /= 10;
  } while (number);

  redcom_array_insert_memory_sized_function(array, element_size, current, (size_t) (end - current), file, line);
  free(buffer);
}

RED_DEF boolean redcom_array_starts_with_memory_sized(const RedcomArray *array, size_t element_size, const RedcomElement *start, size_t length) {
  if (redcom_array_get_count_in_bytes_function(array, element_size) < length) return false;
  return REDCOM_MEMORY_SIZED_COMPARE(redcom_array_get_array(array), start, length) == 0;
}

RED_DEF boolean redcom_array_starts_with_memory_unsized(const RedcomArray *array, size_t element_size, const char *start) {
  return redcom_array_starts_with_memory_sized(array, element_size, start, REDCOM_CSTRING_LENGTH(start) / element_size);
}

RED_DEF boolean redcom_array_starts_with_array(const RedcomArray *array, size_t element_size, const RedcomArray *start) {
  return redcom_array_starts_with_memory_sized(array, element_size, redcom_array_get_array(start), redcom_array_get_count_in_bytes_function(start, element_size));
}

RED_DEF boolean redcom_array_cut_once_function(RedcomArray *array, size_t element_size) {
  return redcom_array_cut_function(array, element_size, 1);
}

RED_DEF boolean redcom_array_cut_function(RedcomArray *array, size_t element_size, size_t count) {
  RedcomArrayViewHeader *header;
  header = array;
  if (redcom_array_get_count(array) < count) return false;
  header->first = redcom_array_get_element_at_index_function(array, element_size, count);
  header->count -= count;
  return true;
}

RED_DEF size_t redcom_array_index_of_memory_sized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory, size_t length) {
  size_t i, remaining_length;
  const RedcomElement *compare;
  remaining_length = redcom_array_get_count_in_bytes_function(array, element_size);
  for (i = 0; i < redcom_array_get_count(array); i++) {
    if (remaining_length < length) return redcom_array_get_count(array);
    compare = redcom_array_get_element_at_index_function(array, element_size, i);
    if (REDCOM_MEMORY_SIZED_COMPARE(compare, memory, element_size) == 0) break;
  }
  return i;
}

RED_DEF size_t redcom_array_index_of_memory_unsized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory) {
  return redcom_array_index_of_memory_sized_function(array, element_size, memory, REDCOM_CSTRING_LENGTH(memory));
}

RED_DEF size_t redcom_array_index_of_array_function(const RedcomArray *array1, size_t element_size1, const RedcomArray *array2, size_t element_size2) {
  return redcom_array_index_of_memory_sized_function(array1, element_size1, redcom_array_get_array(array2), redcom_array_get_count_in_bytes_function(array2, element_size2));
}

RED_DEF boolean redcom_array_contains_memory_sized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory, size_t length) {
  return redcom_array_index_of_memory_sized_function(array, element_size, memory, length) < redcom_array_get_count(array);
}

RED_DEF boolean redcom_array_contains_memory_unsized_function(const RedcomArray *array, size_t element_size, const RedcomElement *memory) {
  return redcom_array_contains_memory_sized_function(array, element_size, memory, REDCOM_CSTRING_LENGTH(memory));
}

RED_DEF boolean redcom_array_contains_array_function(const RedcomArray *array1, size_t element_size1, const RedcomArray *array2, size_t element_size2) {
  return redcom_array_contains_memory_sized_function(array1, element_size1, redcom_array_get_array(array2), redcom_array_get_count_in_bytes_function(array2, element_size2));
}

RED_DEF boolean redcom_array_equals_array_function(const RedcomArray *array1, size_t element_size1, const RedcomArray *array2, size_t element_size2) {
  const RedcomArrayViewHeader *header1, *header2;
  size_t size;
  header1 = array1;
  header2 = array2;
  size = header1->count * element_size1;
  if (size != header2->count * element_size2) return 0;
  return REDCOM_MEMORY_SIZED_COMPARE(header1->first, header2->first, size) == 0;
}

RED_DEF void redcom_array_replace_memory_sized_with_memory_sized_function(RedcomArray *array, size_t element_size, const void *find, size_t find_length, const void *replace, size_t replace_length, const char *file, unsigned int line) {
  RedcomRegion buffer, view;
  RedcomArrayViewHeader *header;
  size_t i;
  size_t view_first, header_first;

  header = array;
  if (header->count * element_size < find_length) return;
  redcom_array_init_from_memory_sized_function(&view, header->first, header->count);
  while (view.count) {
    if (view.first == find) {
      if (view.count < find_length) return;
      for (i = 0; i < find_length; i++) {
        if (view.first[i] != ((const char *) find)[i]) break;
      }

      if (i == find_length) break;
      redcom_array_cut_function(&view, element_size, i);
    }

    redcom_array_cut_once_function(&view, element_size);
  }

  if (view.count == 0) return;

  REDCOM_MEMORY_SET(&buffer, 0, sizeof buffer);

  /*
    0123456789
      ^ view.first
    ^ array->first
    (size_t) (view.first - array->first) == 2
    replace from array->first[2 + find_length]
    keep
      array->count - (size_t) (view.first - array->first) - find_length
    buffer
   */

  view_first = (size_t) view.first;
  header_first = (size_t) header->first;

  redcom_array_insert_memory_sized_function(&buffer, element_size, view.first + find_length * element_size, header->count - view_first - header_first - find_length, file, line);
  redcom_assert_from(header->count >= buffer.count + find_length, file, line, "Unreachable.");
  header->count -= (buffer.count + find_length);
  redcom_array_insert_memory_sized_function(array, element_size, replace, replace_length, file, line);
  redcom_unreachable_condition_from(buffer.first == nullptr, file, line);
  redcom_array_insert_memory_sized_function(array, element_size, buffer.first, buffer.count, file, line);

  free(buffer.first);
}

RED_DEF void redcom_array_replace_memory_sized_with_memory_unsized_function(RedcomArray *array, size_t element_size, const void *find, size_t find_length, const void *replace, const char *file, unsigned int line) {
  redcom_array_replace_memory_sized_with_memory_sized_function(array, element_size, find, find_length, replace, REDCOM_CSTRING_LENGTH(replace), file, line);
}

RED_DEF void redcom_array_replace_memory_unsized_with_memory_sized_function(RedcomArray *array, size_t element_size, const void *find, const void *replace, size_t replace_length, const char *file, unsigned int line) {
  redcom_array_replace_memory_sized_with_memory_sized_function(array, element_size, find, REDCOM_CSTRING_LENGTH(find), replace, replace_length, file, line);
}

RED_DEF void redcom_array_replace_memory_unsized_with_memory_unsized_function(RedcomArray *array, size_t element_size, const void *find, const void *replace, const char *file, unsigned int line) {
  redcom_array_replace_memory_sized_with_memory_sized_function(array, element_size, find, REDCOM_CSTRING_LENGTH(find), replace, REDCOM_CSTRING_LENGTH(replace), file, line);
}

RED_DEF void redcom_array_replace_array_with_array_function(RedcomArray *array, size_t element_size, const RedcomArray *find, size_t find_element_size, const RedcomArray *replace, size_t replace_element_size, const char *file, unsigned int line) {
  RedcomArrayViewHeader *array_header;
  const RedcomArrayViewHeader *find_header, *replace_header;

  array_header = array;
  find_header = find;
  replace_header = replace;

  redcom_array_replace_memory_sized_with_memory_sized_function(array_header, element_size, find_header->first, find_header->count * find_element_size, replace_header->first, replace_header->count * replace_element_size, file, line);
}

/*
  ############################################################
  ################# BUILD SYSTEM OPERATIONS ##################
  ############################################################
*/

RED_DEF boolean redcom_program_needs_rebuild(const char *program_path, const char *source_path) {
  return redcom_program_needs_rebuild_multiple_sources(program_path, &source_path, 1);
}

RED_DEF boolean redcom_program_needs_rebuild_multiple_sources(const char *program_path, const char **sources_paths, size_t sources_count) {
  time_t source_modified, last_modified, program_modified;
  struct stat source_statbuf, program_statbuf;
  size_t i;

  source_modified = 0;
  last_modified = 0;
  program_modified = 0;
  REDCOM_MEMORY_SET(&source_statbuf, 0, sizeof source_statbuf);
  REDCOM_MEMORY_SET(&program_statbuf, 0, sizeof program_statbuf);

  for (i = 0; i < sources_count; i++) {
    if (!redcom_file_get_time(sources_paths[i], &source_statbuf)) abort();
    last_modified = source_statbuf.st_mtime;
    if (last_modified > source_modified) source_modified = last_modified;
  }

  if (!redcom_file_get_time(program_path, &program_statbuf)) abort();
  if (errno == ENOENT) return true; /* Refer to the error check in get_file_time */
  program_modified = program_statbuf.st_mtime;
  return source_modified > program_modified;
}

RED_DEF boolean redcom_file_get_time(const char *path, struct stat *statbuf) {
  int result;
  result = stat(path, statbuf);
  if (result == -1) {
    fprintf(stderr, "Error: couldn't get time for %s\n", path);
    /* If the file cannot be found, this could mean the binary */
    /* executable doesn't exist when its last modified time is grabbed */
    /* for comparison with any of the source code files, so this */
    /* should return true since a missing binary file output should */
    /* mean recompilation is, in fact, necessary. */
    if (errno == ENOENT) return true;
    return false;
  }
  return true;
}

/*
  ############################################################
  ##################### FLAG OPERATIONS ######################
  ############################################################
*/

REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_FLAG_TYPE_COUNT == 3, "Supported flag type count has changed. Update relevant structs and functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(sizeof(RedcomFlag) == 48, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_OFFSET_OF(RedcomFlag, padding) == 30, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_SIZE_OF_MEMBER(RedcomFlag, padding) == 2, "Flag struct has changed. Update relevant functions accordingly.");
RED_DEF void redcom_flag_alloc_in_flags_function(RedcomFlagsGeneric *flags, size_t element_size, const char *name_short, const char *name_long, const char *description, RedcomFlagType flag_type, RedcomFlagValue default_value, const char *file, unsigned int line) {
  RedcomFlag flag;
  REDCOM_MEMORY_SET(&flag, 0, sizeof flag);
  flag.name_short = name_short;
  flag.name_long = name_long;
  flag.description = description;
  flag.type = flag_type;
  flag.mandatory = false;
  flag.default_value = default_value;
  redcom_array_insert_function(flags, element_size, &flag, file, line);
}

REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_FLAG_TYPE_COUNT == 3, "Supported flag type count has changed. Update relevant structs and functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(sizeof(RedcomFlag) == 48, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_OFFSET_OF(RedcomFlag, padding) == 30, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_SIZE_OF_MEMBER(RedcomFlag, padding) == 2, "Flag struct has changed. Update relevant functions accordingly.");
RED_DEF void redcom_flag_alloc_mandatory_in_flags_function(RedcomFlagsGeneric *flags, size_t element_size, const char *name_short, const char *name_long, const char *description, RedcomFlagType flag_type, RedcomFlagValue default_value, const char *file, unsigned int line) {
  RedcomFlag flag;
  REDCOM_MEMORY_SET(&flag, 0, sizeof flag);
  flag.name_short = name_short;
  flag.name_long = name_long;
  flag.description = description;
  flag.type = flag_type;
  flag.mandatory = true;
  flag.default_value = default_value;
  redcom_array_insert_function(flags, element_size, &flag, file, line);
}

RED_DEF RedcomFlag *redcom_flags_get_flag_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index) {
  RedcomFlag *result;
  result = redcom_array_get_element_at_index_function(flags, element_size, index);
  return result;
}

RED_DEF boolean redcom_flags_get_flag_bool_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index, const char *file, unsigned int line) {
  const RedcomFlag *header;
  boolean result;
  header = redcom_flags_get_flag_at_index_function(flags, element_size, index);
  redcom_assert_from(header->type == REDCOM_FLAG_TYPE_BOOLEAN, file, line, "Attempted to read boolean flag from a non-boolean flag.");
  result = header->value.on;
  return result;
}

RED_DEF u64 redcom_flags_get_flag_number_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index, const char *file, unsigned int line) {
  const RedcomFlag *header;
  u64 result;
  header = redcom_flags_get_flag_at_index_function(flags, element_size, index);
  redcom_assert_from(header->type == REDCOM_FLAG_TYPE_UNSIGNED_64, file, line, "Attempted to read number flag from a non-number flag.");
  result = header->value.number;
  return result;
}

RED_DEF const char *redcom_flags_get_flag_cstring_at_index_function(const RedcomFlagsGeneric *flags, size_t element_size, size_t index, const char *file, unsigned int line) {
  RedcomFlag *header;
  const char *result;
  header = redcom_flags_get_flag_at_index_function(flags, element_size, index);
  redcom_assert_from(header->type == REDCOM_FLAG_TYPE_CSTRING, file, line, "Attempted to read string flag from a non-string flag.");
  result = header->value.cstring;
  return result;
}

RED_DEF boolean redcom_parse_numeric_argument(const char *arg, u64 *result) {
  size_t i;
  char c;
  *result = 0;
  for (i = 0; i < REDCOM_CSTRING_LENGTH(arg); i++) {
    c = arg[i];
    if (c < '0' || c > '9') {
      fprintf(stderr, "Failed to parse number %s.\n", arg);
      return false;
    }
    *result = *result * 10 + (u64) (c - '0');
  }
  return true;
}

REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_FLAG_TYPE_COUNT == 3, "Supported flag type count has changed. Update relevant structs and functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(sizeof(RedcomFlag) == 48, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_OFFSET_OF(RedcomFlag, padding) == 30, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_SIZE_OF_MEMBER(RedcomFlag, padding) == 2, "Flag struct has changed. Update relevant functions accordingly.");
RED_DEF boolean redcom_flags_parse_function(RedcomArgsGeneric *args, size_t element_size, RedcomElement *iterator, RedcomFlagsGeneric *flags, size_t flags_element_size, const char *file, unsigned int line) {
  size_t i;
  u64 value;
  RedcomFlag *flag;
  const char **arg;
  if (!redcom_array_iterator_first_function(args, element_size, iterator)) return false;
  arg = *(void **) iterator;
  do {
    for (i = 0; i < redcom_array_get_count(flags); i++) {
      flag = redcom_flags_get_flag_at_index_function(flags, flags_element_size, i);
      arg = *(void **) iterator;
      if (REDCOM_CSTRING_UNSIZED_COMPARE(*arg, flag->name_short) != 0 &&
          REDCOM_CSTRING_UNSIZED_COMPARE(*arg, flag->name_long) != 0) continue;
      flag->parsed = 1;
      switch (flag->type) {
      case REDCOM_FLAG_TYPE_BOOLEAN:
        flag->value.on = true;
        break;
      case REDCOM_FLAG_TYPE_UNSIGNED_64:
        if (!redcom_array_iterator_next_function(args, element_size, iterator)) return false;
        arg = *(void **) iterator;
        if (!redcom_parse_numeric_argument(*arg, &value)) return false;
        flag->value.number = value;
        break;
      case REDCOM_FLAG_TYPE_CSTRING:
        if (!redcom_array_iterator_next_function(args, element_size, iterator)) return false;
        arg = *(void **) iterator;
        flag->value.cstring = *arg;
        break;
      case REDCOM_FLAG_TYPE_COUNT: default:
        redcom_unreachable_from(file, line);
        break;
      }
      break;
    }
  } while (redcom_array_iterator_next_function(args, element_size, iterator));

  for (i = 0; i < redcom_array_get_count(flags); i++) {
    flag = redcom_flags_get_flag_at_index_function(flags, flags_element_size, i);
    if (flag->parsed) continue;
    flag->value = flag->default_value;
  }
  return true;
}

/* TODO: maybe add padding but that might be a bit much */
RED_DEF boolean redcom_flags_check_for_mandatory_flags_function(const RedcomFlagsGeneric *flags, size_t element_size, boolean log_errors) {
  const RedcomFlag *flag;
  size_t i;
  boolean result;
  result = true;
  for (i = 0; i < redcom_array_get_count(flags); i++) {
    flag = redcom_array_get_element_at_index_function(flags, element_size, i);
    if (!flag->mandatory) continue;
    if (!flag->parsed) {
      if (!log_errors) return false;
      fprintf(stderr, "Error: flag `%s` | `%s` is mandatory!\n", flag->name_short, flag->name_long);
      result = false;
    }
  }
  return result;
}

RED_DEF size_t redcom_max_pad_from_max_length(size_t max_length) {
  size_t max_pad, max_pad_rem;
  max_pad = max_length;
  max_pad_rem = max_pad % 4;
  if (max_pad_rem != 0) max_pad += (4 - max_pad_rem);
  if (max_pad <= max_length + 1) max_pad += 2;
  return max_pad;
}

REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_FLAG_TYPE_COUNT == 3, "Supported flag type count has changed. Update relevant structs and functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(sizeof(RedcomFlag) == 48, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_OFFSET_OF(RedcomFlag, padding) == 30, "Flag struct has changed. Update relevant functions accordingly.");
REDCOM_BUILTIN_STATIC_ASSERT(REDCOM_SIZE_OF_MEMBER(RedcomFlag, padding) == 2, "Flag struct has changed. Update relevant functions accordingly.");
RED_DEF void redcom_print_usage_function(FILE *output_file, const char *program_name, const RedcomFlagsGeneric *flags, size_t element_size, const char *file, unsigned int line) {
  const RedcomFlag *flag;
  size_t i, length;
  size_t name_short_max_length, name_long_max_length;
  size_t name_short_max_pad, name_long_max_pad;
  size_t name_short_pad, name_long_pad;
  boolean flag_default_bool;
  size_t flag_default_number;
  const char *flag_default_string;

  length = 0;
  name_short_max_length = 0;
  name_long_max_length = 0;
  fprintf(output_file, "Usage: %s [FLAGS]\n\n", program_name);
  fprintf(output_file, "FLAGS:\n");

  for (i = 0; i < redcom_array_get_count(flags); i++) {
    flag = redcom_flags_get_flag_at_index_function(flags, element_size, i);
    switch (flag->type) {
    case REDCOM_FLAG_TYPE_BOOLEAN:
      length = REDCOM_CSTRING_LENGTH(flag->name_short);
      if (length > name_short_max_length) name_short_max_length = length;
      length = REDCOM_CSTRING_LENGTH(flag->name_long);
      if (length > name_long_max_length) name_long_max_length = length;
      break;
    case REDCOM_FLAG_TYPE_UNSIGNED_64:
      length = REDCOM_CSTRING_LENGTH(flag->name_short) + REDCOM_CSTRING_LENGTH(" <number>");
      if (length > name_short_max_length) name_short_max_length = length;
      length = REDCOM_CSTRING_LENGTH(flag->name_long) + REDCOM_CSTRING_LENGTH(" <number>");
      if (length > name_long_max_length) name_long_max_length = length;
      break;
    case REDCOM_FLAG_TYPE_CSTRING:
      length = REDCOM_CSTRING_LENGTH(flag->name_short) + REDCOM_CSTRING_LENGTH(" <string>");
      if (length > name_short_max_length) name_short_max_length = length;
      length = REDCOM_CSTRING_LENGTH(flag->name_long) + REDCOM_CSTRING_LENGTH(" <string>");
      if (length > name_long_max_length) name_long_max_length = length;
      break;
    case REDCOM_FLAG_TYPE_COUNT: default:
      redcom_unreachable_from(file, line);
      break;
    }
  }

  name_short_max_pad = redcom_max_pad_from_max_length(name_short_max_length);
  name_long_max_pad = redcom_max_pad_from_max_length(name_long_max_length);

  for (i = 0; i < redcom_array_get_count(flags); i++) {
    flag = redcom_flags_get_flag_at_index_function(flags, element_size, i);
    name_short_pad = name_short_max_pad - REDCOM_CSTRING_LENGTH(flag->name_short);
    name_long_pad = name_long_max_pad - REDCOM_CSTRING_LENGTH(flag->name_long);
    switch (flag->type) {
    case REDCOM_FLAG_TYPE_BOOLEAN:
      flag_default_bool = flag->default_value.on;
      fprintf(output_file, "%s%*s| %s%*s:\n",
              flag->name_short, (int) name_short_pad, "",
              flag->name_long, (int) name_long_pad, "");
      fprintf(output_file, "    %s\n", flag->description);
      fprintf(output_file, "    Default value: %s.\n", flag_default_bool ? "true" : "false");
      fprintf(output_file, "    Mandatory: %s.\n", flag->mandatory ? "true" : "false");
      break;
    case REDCOM_FLAG_TYPE_UNSIGNED_64:
      flag_default_number = flag->default_value.number;
      name_short_pad -= REDCOM_CSTRING_LENGTH(" <number>");
      name_long_pad -= REDCOM_CSTRING_LENGTH(" <number>");
      fprintf(output_file, "%s <number>%*s| %s <number>%*s:\n",
              flag->name_short, (int) name_short_pad, "",
              flag->name_long, (int) name_long_pad, "");
      fprintf(output_file, "    %s\n", flag->description);
      fprintf(output_file, "    Default value: " U64_FMT ".\n", flag_default_number);
      fprintf(output_file, "    Mandatory: %s.\n", flag->mandatory ? "true" : "false");
      break;
    case REDCOM_FLAG_TYPE_CSTRING:
      flag_default_string = flag->default_value.cstring;

      name_short_pad -= REDCOM_CSTRING_LENGTH(" <string>");
      name_long_pad -= REDCOM_CSTRING_LENGTH(" <string>");
      fprintf(output_file, "%s <string>%*s| %s <string>%*s:\n",
              flag->name_short, (int) name_short_pad, "",
              flag->name_long, (int) name_long_pad, "");
      fprintf(output_file, "    %s\n", flag->description);
      fprintf(output_file, "    Default value: %s.\n", flag_default_string);
      fprintf(output_file, "    Mandatory: %s.\n", flag->mandatory ? "true" : "false");
      break;
    case REDCOM_FLAG_TYPE_COUNT: default:
      redcom_unreachable_from(file, line);
      break;
    }
  }
  putchar('\n');
}

/*
  ############################################################
  ##################### ARENA OPERATIONS #####################
  ############################################################
*/

RED_DEF void redcom_arena_insert_region_function(RedcomArenaGeneric *arena, size_t element_size, size_t reserve, const char *file, unsigned int line) {
  RedcomRegion region;
  REDCOM_MEMORY_SET(&region, 0, sizeof region);
  if (REDCOM_ARENA_DEFAULT_RESERVE > reserve) reserve = REDCOM_ARENA_DEFAULT_RESERVE;
  redcom_array_reserve_function(&region, sizeof *region.first, reserve, file, line);
  region.reserved = reserve;
  redcom_array_insert_function(arena, element_size, &region, file, line);
}

RED_DEF RedcomElement *redcom_region_alloc_function(RedcomRegionGeneric *region, size_t reserve, const char *file, unsigned int line) {
  RedcomRegion *header;
  RedcomElement *result;
  header = region;
  redcom_assert_from(header->count + reserve <= header->reserved, file, line, "Unreachable.");
  redcom_assert_from(header->first != NULL, file, line, "Unreachable.");
  result = header->first + header->count;
  header->count += reserve;
  return result;
}

RED_DEF RedcomElement *redcom_arena_alloc_function(RedcomArenaGeneric *arena, size_t element_size, size_t reserve, const char *file, unsigned int line) {
  RedcomRegion *region;
  size_t i;
  for (i = 0; i < redcom_array_get_count(arena); i++) {
    region = redcom_array_get_element_at_index_function(arena, element_size, i);
    if (region->count + reserve > region->reserved) continue;
    return redcom_region_alloc_function(region, reserve, file, line);
  }
  redcom_arena_insert_region_function(arena, element_size, reserve, file, line);
  region = redcom_array_get_element_at_index_function(arena, element_size, i);
  return redcom_region_alloc_function(region, reserve, file, line);
}

RED_DEF void redcom_arena_free_function(RedcomArenaGeneric *arena, size_t element_size) {
  RedcomRegion *region;
  size_t i;
  for (i = 0; i < redcom_array_get_count(arena); i++) {
    region = redcom_array_get_element_at_index_function(arena, element_size, i);
    if (region->first) free(region->first);
  }
}

/*
  ############################################################
  ############### TEMPORARY BUFFER OPREATIONS ################
  ############################################################
*/

RED_DEF const char *redcom_temporary_format_function(const char *file, unsigned int line, const char *format, ...) {
  char *result;
  size_t length;
  va_list args;

  /* Get the size required for the format printing. */
  va_start(args, format);
  result = redcom_temporary_buffer + redcom_temporary_buffer_cursor;
  length = (size_t) REDCOM_CSTRING_SIZED_PRINT_FORMAT_VA_LIST(nullptr, 0, format, args) + 1;
  va_end(args);

  redcom_assert_from(redcom_temporary_buffer_cursor + length < REDCOM_TEMPORARY_BUFFER_SIZE, file, line, "Temporary buffer overflow.");

  /* Format print into the temporary buffer. */
  va_start(args, format);
  REDCOM_CSTRING_SIZED_PRINT_FORMAT_VA_LIST(result, REDCOM_TEMPORARY_BUFFER_SIZE - redcom_temporary_buffer_cursor, format, args);
  redcom_temporary_buffer_cursor += length;
  va_end(args);

  return result;
}

RED_DEF size_t redcom_temporary_buffer_cursor_get(void) {
  return redcom_temporary_buffer_cursor;
}

RED_DEF void redcom_temporary_buffer_cursor_set(size_t cursor) {
  redcom_temporary_buffer_cursor = cursor;
}

/*
  ############################################################
  ############### STANDARD LIBRARY REPLACEMENT ###############
  ############################################################
*/

RED_DEF int redcom_fseek(FILE *stream, RedcomFileSize offset, int origin) {
#if defined(__WIN32)
  return _fseeki64(stream, offset, origin);
#else

#if defined(__linux__)
  return fseek(stream, offset, origin);
#endif /* __linux__ */

#endif /* __WIN32 */
}

RED_DEF RedcomFileSize redcom_ftell(FILE *stream) {
#if defined(__WIN32)
  return _ftelli64(stream);
#else

#if defined(__linux__)
  return ftell(stream);
#endif /* __linux__ */

#endif /* __WIN32 */
}

RED_DEF void redcom_abort_format(const char *format, ...) {
  va_list args;
  va_start(args, format);
  redcom_abort_format_va_list(format, args);
  va_end(args);
}

RED_DEF void redcom_abort_format_va_list(const char *format, va_list format_arguments) {
  vfprintf(stderr, format, format_arguments);
  fprintf(stderr, "\n");
  fflush(stderr);
  abort();
  REDCOM_BUILTIN_UNREACHABLE();
}

RED_DEF void redcom_assert_function(boolean condition, const char *file, unsigned int line, const char *message) {
  if (condition) return;
  fprintf(stderr, "%s:%u: %s\n", file, line, message);
  abort();
}

RED_DEF void redcom_assert_format_function(boolean condition, const char *file, unsigned int line, const char *message, ...) {
  va_list args;
  va_start(args, message);
  redcom_assert_format_va_list_function(condition, file, line, message, args);
  va_end(args);
}

RED_DEF void redcom_assert_format_va_list_function(boolean condition, const char *file, unsigned int line, const char *message, va_list format_arguments) {
  if (condition) return;
  fprintf(stderr, "%s:%u: ", file, line);
  redcom_abort_format_va_list(message, format_arguments);
  REDCOM_BUILTIN_UNREACHABLE();
}

RED_DEF void redcom_assert_from_function(boolean condition, const char *file, unsigned int line, const char *origin_file, unsigned int origin_line, const char *message) {
  if (condition) return;
  fprintf(stderr, "%s:%u: %s\n", file, line, message);
  fprintf(stderr, "%s:%u: Called from here.\n", origin_file, origin_line);
  abort();
}

RED_DEF void redcom_unreachable_function(const char *file, unsigned int line) {
  redcom_assert_function(false, file, line, "Unreachable.");
  REDCOM_BUILTIN_UNREACHABLE();
}

RED_DEF void redcom_unreachable_from_function(const char *file, unsigned int line, const char *origin_file, unsigned int origin_line) {
  redcom_assert_from_function(false, file, line, origin_file, origin_line, "Unreachable.");
  REDCOM_BUILTIN_UNREACHABLE();
}

RED_DEF void redcom_unreachable_condition_function(boolean condition, const char *file, unsigned int line) {
  if (!condition) return;
  redcom_unreachable_function(file, line);
}

RED_DEF void redcom_unreachable_condition_from_function(boolean condition, const char *file, unsigned int line, const char *origin_file, unsigned int origin_line) {
  if (!condition) return;
  redcom_unreachable_from_function(file, line, origin_file, origin_line);
}

RED_DEF void redcom_todo_function(const char *file, unsigned int line, const char *message) {
  redcom_assert_format_function(false, file, line, "TODO: %s", message);
  REDCOM_BUILTIN_UNREACHABLE();
}

RED_DEF void redcom_todo_format_function(const char *file, unsigned int line, const char *message, ...) {
  va_list args;
  va_start(args, message);
  redcom_assert_format_va_list_function(false, file, line, message, args);
  va_end(args);
  REDCOM_BUILTIN_UNREACHABLE();
}

RED_DEF int redcom_cstring_sized_print_format(char *cstring, size_t length, const char *format, ...) {
  va_list args;
  int result;
  va_start(args, format);
  result = redcom_cstring_sized_print_format_va_list(cstring, length, format, args);
  va_end(args);
  return result;
}

RED_DEF int redcom_cstring_sized_print_format_va_list(char *cstring, size_t length, const char *format, va_list format_arguments) {
#define NUMBER_BUFFER_SIZE 20
  size_t result;
  const char *end, *current, *cstring_arg;
  size_t current_length, cstring_length, pad_length;
  u64 number_arg;
  i64 signed_number_arg;

  size_t number_buffer_cursor, number_buffer_length;
  static char number_buffer[NUMBER_BUFFER_SIZE];
  char digit;

  boolean current_is_number, current_is_cstring, current_is_pad_left, current_is_pad_right;

  end = cstring + length;
  result = 0;

  current = format;
  current_length = 0;

  while (*format) {
    switch (*format) {
    case '%':
      format++;
      redcom_assert(*format != '\0', "Cannot handle singular \'%\' sign.");
      current_is_number = false;
      current_is_cstring = false;
      current_is_pad_left = false;
      current_is_pad_right = false;
      pad_length = 0;
      if (cstring) {
        redcom_assert(cstring + current_length < end, "Invalid memory access.");
        REDCOM_MEMORY_COPY(cstring, current, current_length);
        cstring += current_length;
      }
      result += current_length;
      switch (*format) {
      case '%':
        /* %% -> % literal */
        if (cstring) {
          redcom_assert(cstring < end, "Invalid memory access.");
          *cstring = '%';
          cstring++;
        }
        result++;
        break;

        /* handle numbers */
      case 'd':
        /* %d -> signed int */
        signed_number_arg = (i64) va_arg(format_arguments, int);
        if (signed_number_arg < 0) {
          if (cstring) {
            redcom_assert(cstring < end, "Invalid memory access.");
            *cstring = '-';
            cstring++;
          }
          result++;
          signed_number_arg *= -1;
        }
        number_arg = (u64) signed_number_arg;
        current_is_number = true;
        break;
      case 'u':
        /* %u -> unsigned int */
        number_arg = (u64) va_arg(format_arguments, unsigned int);
        current_is_number = true;
        break;
      case 'l':
        format++;
        redcom_assert(*format != '\0', "Cannot handle \'%l\' format.");
        switch (*format) {
        case 'd':
          /* %ld -> signed long int */
          signed_number_arg = va_arg(format_arguments, i64);
          if (signed_number_arg < 0) {
            if (cstring) {
              redcom_assert(cstring < end, "Invalid memory access.");
              *cstring = '-';
              cstring++;
            }
            result++;
            signed_number_arg *= -1;
          }
          number_arg = (u64) signed_number_arg;
          current_is_number = true;
          break;
        case 'u':
          /* %lu -> unsigned long int */
          number_arg = va_arg(format_arguments, u64);
          current_is_number = true;
          break;
        default:
          redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%l%c` isn't supported as of now.\n", *format);
          break;
        }
        break;
      case 'z':
        format++;
        redcom_assert(*format != '\0', "Cannot handle \'%z\' format.");
        switch (*format) {
        case 'u':
          /* %zu -> size_t */
          number_arg = va_arg(format_arguments, size_t);
          current_is_number = true;
          break;
        default:
          redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%z%c` isn't supported as of now.\n", *format);
          break;
        }
        break;

        /* handle characters */
      case 'c':
        /* %c -> character */
        digit = (char) va_arg(format_arguments, int);
        if (cstring) {
          redcom_assert(cstring < end, "Invalid memory access.");
          *cstring = digit;
          cstring++;
        }
        result++;
        break;

        /* handle cstrings */
      case 's':
        /* %s -> unsized cstring */
        cstring_arg = va_arg(format_arguments, const char *);
        cstring_length = REDCOM_CSTRING_LENGTH(cstring_arg);
        current_is_cstring = true;
        break;
      case '.':
        format++;
        redcom_assert(*format != '\0', "Cannot handle \'%.\' format.");
        switch (*format) {
        case '*':
          format++;
          redcom_assert(*format != '\0', "Cannot handle \'%.*\' format.");
          switch (*format) {
          case 's':
            /* %.*s -> sized cstring */
            /*
              Slight bug thing maybe: glibc seems to handle weird
              subtle bugs by correcting your incorrect input, but I'm
              not gonna bother trying to do that.
            */
            cstring_length = (size_t) va_arg(format_arguments, int);
            cstring_arg = va_arg(format_arguments, const char *);
            current_is_cstring = true;
            break;
          default:
            redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%.*%c` isn't supported as of now.\n", *format);
            break;
          }
          break;
        default:
          redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%.%c` isn't supported as of now.\n", *format);
          break;
        }
        break;

      case '*':
        format++;
        redcom_assert(*format != '\0', "Cannot handle \'%*\' format.");
        switch (*format) {
        case '.':
          format++;
          redcom_assert(*format != '\0', "Cannot handle \'%*\' format.");
          switch (*format) {
          case 's':
            /* %*.s -> padding */
            /*
              for some reason, glibc seems to treat this as just
              padding, completely disregarding the following string
              argument, so I'm not gonna bother do anything different
            */
            cstring_length = (size_t) va_arg(format_arguments, int);
            cstring_arg = va_arg(format_arguments, const char *);
            if (cstring) {
              redcom_assert(cstring + cstring_length < end, "Invalid memory access.");
              memset(cstring, ' ', cstring_length);
              cstring += cstring_length;
            }
            result += cstring_length;
            break;
          default:
            redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%*.%c` isn't supported as of now.\n", *format);
            break;
          }
          break;
        case 's':
          /* %*s -> left-padded unsized cstring */
          signed_number_arg = (i64) va_arg(format_arguments, int);
          cstring_arg = va_arg(format_arguments, const char *);
          cstring_length = REDCOM_CSTRING_LENGTH(cstring_arg);
          if (signed_number_arg < 0) {
            signed_number_arg *= -1;
            current_is_pad_right = true;
          } else current_is_pad_left = true;
          pad_length = (size_t) signed_number_arg;
          if (pad_length < cstring_length) pad_length = 0;
          else pad_length -= cstring_length;
          current_is_cstring = true;
          break;
        default:
          redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%*%c` isn't supported as of now.\n", *format);
          break;
        }
        break;

      default:
        redcom_todo_format_function(REDCOM_LOCATION, "Format specifier `%%%c` isn't supported as of now.\n", *format);
        break;
      }

      if (current_is_number) {
        number_buffer_cursor = NUMBER_BUFFER_LENGTH;
        do {
          redcom_assert(number_buffer_cursor > 0, "Invalid memory access.");
          digit = (char) (number_arg % 10 + '0');
          number_buffer[--number_buffer_cursor] = digit;
          number_arg /= 10;
        } while (number_arg);
        number_buffer_length = NUMBER_BUFFER_SIZE - number_buffer_cursor;
        if (cstring) {
          redcom_assert(cstring + number_buffer_length < end, "Invalid memory access.");
          REDCOM_MEMORY_COPY(cstring, number_buffer + number_buffer_cursor, number_buffer_length);
          cstring += number_buffer_length;
        }
        result += number_buffer_length;
      } else if (current_is_cstring) {
        if (current_is_pad_left) {
          if (cstring) {
            redcom_assert(cstring + pad_length < end, "Invalid memory access.");
            memset(cstring, ' ', pad_length);
            cstring += pad_length;
          }
          result += pad_length;
        }
        if (cstring) {
          redcom_assert(cstring + cstring_length < end, "Invalid memory access.");
          REDCOM_MEMORY_COPY(cstring, cstring_arg, cstring_length);
          cstring += cstring_length;
        }
        result += cstring_length;
        if (current_is_pad_right) {
          if (cstring) {
            redcom_assert(cstring + pad_length < end, "Invalid memory access.");
            memset(cstring, ' ', pad_length);
            cstring += pad_length;
          }
          result += pad_length;
        }
      }

      /*
        Point one ahead of iterator cause it is currently pointing at
        the last character of the format specifier.
      */
      current = format + 1;
      current_length = 0;
      break;
    default:
      current_length++;
      break;
    }
    format++;
  }

  if (cstring) {
    redcom_assert(cstring + current_length < end, "Invalid memory access.");
    REDCOM_MEMORY_COPY(cstring, current, current_length);
    cstring += current_length;
    if (*cstring != '\0') {
      *cstring = 0;
      result++;
    }
  }

  result += current_length;

  return (int) result;
}

RED_DEF void redcom_cstring_copy_sized(char *destination, const char *source, size_t size) {
  /*
    Get to an even 8-byte address to copy in 8-byte chunks, if
    possible.
  */

  while (((size_t) destination % 8) != 0 || ((size_t) source % 8) != 0) {
    if (size == 0) return;
    *destination = *source;
    destination++;
    source++;
    size--;
  }

  /*
    Get to an even 64 byte address if the CPU supports 64-byte vector
    registers, to copy in 64-byte chunks.

    If the CPU doesn't support 64-byte vector registers, try to get to
    an even 32-byte address, to copy in 32-byte chunks.

    If the CPU doesn't support 32-byte vector registers, try to get to
    an even 16-byte address, to copy in 16-byte chunks.

    If the CPU doesn't support 16-byte vector registers, just keep
    copying in 8-byte chunks for as long as possible.
  */

  while (size / 8) {
#ifdef __AVX512F__
    if (((size_t) destination % 64) == 0 && ((size_t) source % 64) == 0) break;
#else

#ifdef __AVX2__
    if (((size_t) destination % 32) == 0 && ((size_t) source % 32) == 0) break;
#else

#ifdef __AVX__
    if (((size_t) destination % 16) == 0 && ((size_t) source % 16) == 0) break;
#endif /* __AVX__ */

#endif /* __AVX2__ */

#endif /* __AVX512F__ */
    *(u64 *) destination = *(const u64 *) source;
    destination += 8;
    source += 8;
    size -= 8;
    if (size == 0) return;
  }

  /*
    Copy by 64-byte chunks if the CPU supports 64-byte vector
    registers.
  */

#ifdef __AVX512F__
  while (size / 64) {
    *(U64Vector8 *) destination = *(const U64Vector8 *) source;
    destination += 64;
    source += 64;
    size -= 64;
  }
#endif /* __AVX512F__ */

  /*
    Copy by 32-byte chunks if the CPU supports 32-byte vector
    registers.
  */

#ifdef __AVX2__
  while (size / 32) {
    *(U64Vector4 *) destination = *(const U64Vector4 *) source;
    destination += 32;
    source += 32;
    size -= 32;
  }
#endif /* __AVX2__ */

  /*
    Copy by 16-byte chunks if the CPU supports 16-byte vector
    registers.
  */

#ifdef __AVX__
  while (size / 16) {
    *(U64Vector2 *) destination = *(const U64Vector2 *) source;
    destination += 16;
    source += 16;
    size -= 16;
  }
#endif /* __AVX__ */

  /*
    Copy whatever remains by 8-byte chunks, then the ramining bytes in
    a 4-byte chunk, then a 2-byte chunk, than a 1-byte chunk, in
    whichever order sums up to the remaining bytes to be copied (0-7
    bytes).
  */

  while (size / 8) {
    *(u64 *) destination = *(const u64 *) source;
    destination += 8;
    source += 8;
    size -= 8;
  }

  if (size / 4) {
    *(u32 *) destination = *(const u32 *) source;
    destination += 4;
    source += 4;
    size -= 4;
  }

  if (size / 2) {
    *(u16 *) destination = *(const u16 *) source;
    destination += 2;
    source += 2;
    size -= 2;
  }

  if (size) {
    *destination = *source;
  }
}

RED_DEF void redcom_cstring_move_sized(char *destination, const char *source, size_t size) {
  char *copy;
  copy = malloc(size);
  redcom_assert(copy != nullptr, "Copy allocation failed.");
  redcom_cstring_copy_sized(copy, source, size);
  redcom_cstring_copy_sized(destination, copy, size);
  free(copy);
}

RED_DEF void redcom_cstring_set_sized(char *destination, u8 byte, size_t size) {
  RedcomBytes64 bytes;
  u64 i, value;
  value = (u64) byte << 56 | (u64) byte << 48 | (u64) byte << 40 | (u64) byte << 32 | (u64) byte << 24 | (u64) byte << 16 | (u64) byte << 8 | byte;
  if (size / 16) {
    for (i = 0; i < REDCOM_ARRAY_LENGTH(bytes.bytes); i++) {
      bytes.bytes[i] = value;
    }
  }

  while (size / 4096) {
    for (i = 0; i < 16; i++) {
      ((RedcomBytes64 *) destination)[i] = bytes;
    }
    destination += 1024;
    for (i = 0; i < 16; i++) {
      ((RedcomBytes64 *) destination)[i] = bytes;
    }
    destination += 1024;
    for (i = 0; i < 16; i++) {
      ((RedcomBytes64 *) destination)[i] = bytes;
    }
    destination += 1024;
    for (i = 0; i < 16; i++) {
      ((RedcomBytes64 *) destination)[i] = bytes;
    }
    destination += 1024;
    size -= 4096;
  }

  while (size / 64) {
    *(RedcomBytes64 *) destination = *(const RedcomBytes64 *) bytes.bytes;
    destination += 64;
    size -= 64;
  }

  if (size / 32) {
    *(RedcomBytes32 *) destination = *(const RedcomBytes32 *) bytes.bytes;
    destination += 32;
    size -= 32;
  }

  if (size / 16) {
    *(RedcomBytes16 *) destination = *(const RedcomBytes16 *) bytes.bytes;
    destination += 16;
    size -= 16;
  }

  if (size / 8) {
    *(u64 *) destination = value;
    destination += 8;
    size -= 8;
  }

  if (size / 4) {
    *(u32 *) destination = (u32) value;
    destination += 4;
    size -= 4;
  }

  if (size / 2) {
    *(u16 *) destination = (u16) value;
    destination += 2;
    size -= 2;
  }

  if (size) {
    *(u8 *) destination = (u8) value;
  }
}

RED_DEF size_t redcom_cstring_length(const char *string) {
  size_t size;
  size = 0;

  while (*string) {
    if (string[1] == 0) {
      size++;
      break;
    }

    if (string[2] == 0 || string[3] == 0) {
      string += 2;
      size += 2;
      continue;
    }

    if (string[4] == 0 || string[5] == 0 || string[6] == 0 || string[7] == 0) {
      string += 4;
      size += 4;
      continue;
    }

    if (string[8] == 0 || string[9] == 0 ||
        string[10] == 0 || string[11] == 0 ||
        string[12] == 0 || string[13] == 0 ||
        string[14] == 0 || string[15] == 0) {
      string += 8;
      size += 8;
      continue;
    }

    if (string[16] == 0 || string[17] == 0 ||
        string[18] == 0 || string[19] == 0 ||
        string[20] == 0 || string[21] == 0 ||
        string[22] == 0 || string[23] == 0 ||
        string[24] == 0 || string[25] == 0 ||
        string[26] == 0 || string[27] == 0 ||
        string[28] == 0 || string[29] == 0 ||
        string[30] == 0 || string[31] == 0) {
      string += 16;
      size += 16;
      continue;
    }

    if (string[32] == 0 || string[33] == 0 ||
        string[34] == 0 || string[35] == 0 ||
        string[36] == 0 || string[37] == 0 ||
        string[38] == 0 || string[39] == 0 ||
        string[40] == 0 || string[41] == 0 ||
        string[42] == 0 || string[43] == 0 ||
        string[44] == 0 || string[45] == 0 ||
        string[46] == 0 || string[47] == 0 ||
        string[48] == 0 || string[49] == 0 ||
        string[50] == 0 || string[51] == 0 ||
        string[52] == 0 || string[53] == 0 ||
        string[54] == 0 || string[55] == 0 ||
        string[56] == 0 || string[57] == 0 ||
        string[58] == 0 || string[59] == 0 ||
        string[60] == 0 || string[61] == 0 ||
        string[62] == 0 || string[63] == 0) {
      string += 32;
      size += 32;
      continue;
    }

    string += 64;
    size += 64;
  }

  return size;
}

RED_DEF int redcom_cstring_unsized_compare(const char *string1, const char *string2) {
  return redcom_cstring_sized_compare(string1, string2, REDCOM_CSTRING_LENGTH(string1));
}

RED_DEF boolean redcom_cstring_unsized_equal(const char *string1, const char *string2) {
  return redcom_cstring_unsized_compare(string1, string2) == 0;
}

RED_DEF int redcom_cstring_sized_compare(const char *string1, const char *string2, size_t size) {
  while (size / 8) {
    if (*(const u64 *) string1 != *(const u64 *) string2) return 1;
    string1 += 8;
    string2 += 8;
    size -= 8;
  }

  if (size / 4) {
    if (*(const u32 *) string1 != *(const u32 *) string2) return 1;
    string1 += 4;
    string2 += 4;
    size -= 4;
  }

  if (size / 2) {
    if (*(const u16 *) string1 != *(const u16 *) string2) return 1;
    string1 += 2;
    string2 += 2;
    size -= 2;
  }

  if (size) {
    if (*string1 != *string2) return 1;
  }

  return 0;
}

RED_DEF boolean redcom_cstring_sized_equal(const char *string1, const char *string2, size_t size) {
  return redcom_cstring_sized_compare(string1, string2, size) == 0;
}

RED_DEF void redcom_memory_copy_sized(void *destination, const void *source, size_t size) {
  redcom_cstring_copy_sized(destination, source, size);
}

RED_DEF void redcom_memory_move_sized(void *destination, const void *source, size_t size) {
  void *copy;
  copy = malloc(size);
  redcom_assert(copy != nullptr, "Copy allocation failed.");
  redcom_memory_copy_sized(copy, source, size);
  redcom_memory_copy_sized(destination, copy, size);
  free(copy);
}

RED_DEF void redcom_memory_set_sized(void *destination, u8 byte, size_t size) {
  redcom_cstring_set_sized(destination, byte, size);
}

RED_DEF size_t redcom_memory_size(const void *memory) {
  return redcom_cstring_length(memory);
}

RED_DEF int redcom_memory_unsized_compare(const void *memory1, const void *memory2) {
  return redcom_cstring_unsized_compare(memory1, memory2);
}

RED_DEF boolean redcom_memory_unsized_equal(const void *memory1, const void *memory2) {
  return redcom_memory_unsized_compare(memory1, memory2) == 0;
}

RED_DEF int redcom_memory_sized_compare(const void *memory1, const void *memory2, size_t size) {
  return redcom_cstring_sized_compare(memory1, memory2, size);
}

RED_DEF boolean redcom_memory_sized_equal(const void *memory1, const void *memory2, size_t size) {
  return redcom_memory_sized_compare(memory1, memory2, size) == 0;
}

/*
  ############################################################
  ###################### MISCELLANEOUS #######################
  ############################################################
*/

RED_DEF clock_t redcom_current_time_get(void) {
  return clock();
}

RED_DEF double redcom_elapsed_time_get(clock_t start, clock_t end) {
  return ((double) end - (double) start) / CLOCKS_PER_SEC;
}

RED_DEF void redcom_elapsed_time_print(clock_t start, clock_t end, const char *subject) {
  printf("\n%s: %.10f\n", subject, redcom_elapsed_time_get(start, end));
}

#endif /* REDCOM_IMPLEMENTATION */
