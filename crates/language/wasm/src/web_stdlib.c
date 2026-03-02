// Web stdlib for Emscripten side module.
// Provides C stdlib functions for grammar WASM side modules.
// Allocator functions (malloc, free, calloc, realloc) are excluded —
// those are provided by the Emscripten main module.

#include <stddef.h>

// --- String functions ---

void *memchr(const void *src, int c, size_t n) {
  const unsigned char *s = src;
  c = (unsigned char)c;
  for (; n && *s != c; s++, n--);
  return n ? (void *)s : 0;
}

int memcmp(const void *lhs, const void *rhs, size_t count) {
  const unsigned char *l = lhs;
  const unsigned char *r = rhs;
  while (count--) {
    if (*l != *r) return *l - *r;
    l++;
    r++;
  }
  return 0;
}

void *memcpy(void *restrict dst, const void *restrict src, size_t size) {
  unsigned char *d = dst;
  const unsigned char *s = src;
  while (size--) *d++ = *s++;
  return dst;
}

void *memmove(void *dst, const void *src, size_t count) {
  unsigned char *d = dst;
  const unsigned char *s = src;
  if (d < s) {
    while (count--) *d++ = *s++;
  } else if (d > s) {
    d += count;
    s += count;
    while (count--) *(--d) = *(--s);
  }
  return dst;
}

void *memset(void *dst, int value, size_t count) {
  unsigned char *p = dst;
  while (count--) *p++ = (unsigned char)value;
  return dst;
}

int strcmp(const char *left, const char *right) {
  while (*left && *left == *right) {
    left++;
    right++;
  }
  return *(unsigned char *)left - *(unsigned char *)right;
}

size_t strlen(const char *str) {
  const char *s = str;
  while (*s) s++;
  return s - str;
}

char *strncat(char *dest, const char *src, size_t n) {
  char *d = dest;
  while (*d) d++;
  while (n-- && *src) *d++ = *src++;
  *d = '\0';
  return dest;
}

int strncmp(const char *left, const char *right, size_t n) {
  while (n-- > 0) {
    if (*left != *right) return *(unsigned char *)left - *(unsigned char *)right;
    if (*left == '\0') break;
    left++;
    right++;
  }
  return 0;
}

char *strncpy(char *dest, const char *src, size_t n) {
  char *d = dest;
  while (n && (*d++ = *src++)) n--;
  while (n--) *d++ = '\0';
  return dest;
}

// --- Wide character classification ---

typedef int wint_t;

int iswalnum(wint_t c) {
  return ((unsigned)c - '0' < 10) ||
         ((unsigned)c - 'a' < 26) ||
         ((unsigned)c - 'A' < 26);
}

int iswalpha(wint_t c) {
  return ((unsigned)c - 'a' < 26) || ((unsigned)c - 'A' < 26);
}

int iswblank(wint_t c) {
  return c == ' ' || c == '\t';
}

int iswdigit(wint_t c) {
  return (unsigned)c - '0' < 10;
}

int iswlower(wint_t c) {
  return (unsigned)c - 'a' < 26;
}

int iswpunct(wint_t c) {
  return (c >= 33 && c <= 47) ||
         (c >= 58 && c <= 64) ||
         (c >= 91 && c <= 96) ||
         (c >= 123 && c <= 126);
}

int iswspace(wint_t c) {
  return c == ' ' || c == '\t' || c == '\n' ||
         c == '\v' || c == '\f' || c == '\r';
}

int iswupper(wint_t c) {
  return (unsigned)c - 'A' < 26;
}

int iswxdigit(wint_t c) {
  return ((unsigned)c - '0' < 10) ||
         ((unsigned)c - 'a' < 6) ||
         ((unsigned)c - 'A' < 6);
}

wint_t towlower(wint_t c) {
  if ((unsigned)c - 'A' < 26) return c | 0x20;
  return c;
}

wint_t towupper(wint_t c) {
  if ((unsigned)c - 'a' < 26) return c & ~0x20;
  return c;
}

// --- ctype ---

int isalpha(int c) {
  return ((unsigned)c - 'a' < 26) || ((unsigned)c - 'A' < 26);
}

// --- assert ---

void __assert_fail(const char *expr, const char *file, int line, const char *func) {
  // In the browser, we can't meaningfully abort.
  // This prevents the import from being unresolved.
  (void)expr;
  (void)file;
  (void)line;
  (void)func;
}
