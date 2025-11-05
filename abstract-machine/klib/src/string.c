// #include <klib.h>
// #include <klib-macros.h>
// #include <stdint.h>

// #if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

// // size_t strlen(const char *s) {
// //   panic("Not implemented");
// // }

// // char *strcpy(char *dst, const char *src) {
// //   panic("Not implemented");
// // }

// // char *strncpy(char *dst, const char *src, size_t n) {
// //   panic("Not implemented");
// // }

// // char *strcat(char *dst, const char *src) {
// //   panic("Not implemented");
// // }

// // int strcmp(const char *s1, const char *s2) {
// //   panic("Not implemented");
// // }

// // int strncmp(const char *s1, const char *s2, size_t n) {
// //   panic("Not implemented");
// // }

// // void *memset(void *s, int c, size_t n) {
// //   panic("Not implemented");
// // }

// // void *memmove(void *dst, const void *src, size_t n) {
// //   panic("Not implemented");
// // }

// // void *memcpy(void *out, const void *in, size_t n) {
// //   panic("Not implemented");
// // }

// // int memcmp(const void *s1, const void *s2, size_t n) {
// //   panic("Not implemented");
// // }

// size_t strlen(const char *src) {
//   int len = 0;
//   assert(src);
//   while(*src++ != '\0') len++;
//   return len;
// }

// char *strcpy(char *dst, const char *src) {
//   char *p = NULL;
//   if(dst == NULL || src == NULL) {
//       return NULL;
//   }
//   p = dst;
//   while((*dst++ = *src++) != '\0');
//   return p;
// }

// char *strncpy(char *dst, const char *src, size_t n) {
//   char *p = NULL;
//   if(dst == NULL || src == NULL) {
//       return NULL;
//   }
//   p = dst;
//   while(n && (*src != '\0')) {
//     *dst++ = *src++;
//     n--;
//   }

//   while(n--) {
//     *dst++ = '\0';
//   }

//   return p;
// }

// char *strcat(char *dest, const char *src) {
//   char *p = dest;
// 	assert((dest != NULL) && (src != NULL));

// 	while (*dest != '\0') {
// 		dest++;
// 	}
// 	while ((*dest++ = *src++) != '\0') { }
// 	return p;
// }

// int strcmp(const char *str1, const char *str2) {
//   while ((*str1) && (*str1 == *str2)) {
// 		str1++;
// 		str2++;
// 	}

// 	if (*(unsigned char*)str1 > *(unsigned char*)str2) {
// 		return 1;
// 	}
// 	else if (*(unsigned char*)str1 < *(unsigned char*)str2) {
// 		return -1;
// 	}
// 	else {
// 		return 0;
// 	}
// }

// int strncmp(const char *s1, const char *s2, size_t n) {
//   while(n && (*s1) && (*s1 == *s2)) {
//     s1++;
//     s2++;
//     n--;
//   }

//   if (n == 0) return 0; 

//   if (*(unsigned char*)s1 > *(unsigned char *)s2) {
//     return 1;
//   } else if (*(unsigned char*)s1 < *(unsigned char *)s2) {
//     return -1;
//   } else {
//     return 0;
//   }
// }

// void *memset(void *dest, int set, size_t len) {
//   if (dest == NULL || len < 0) {
// 		return NULL;
// 	}
// 	char *pdest = (char *)dest;
// 	while (len-- > 0) {
// 		*pdest++ = set;
// 	}
// 	return dest;
// }

// void *memmove(void *dst, const void *src, size_t n) {
//     unsigned char *d = (unsigned char *)dst;
//     const unsigned char *s = (const unsigned char *)src;

//     if (d == NULL || s == NULL) return NULL;
    
//     if (d < s) {
//        while (n--) {
//           *d++ = *s++;
//        }
//     }
//     else if (d > s) {
//         d += n;
//         s += n;
//         while (n--) {
//           *(--d) = *(--s);
//         }
//     }
//     return dst;
// }

// void *memcpy(void *dest, const void *src, size_t count) {
//   if ((src == NULL) || (dest == NULL)) return 0;
//   while (count--) {
//     *(char*)dest++ = *(char*)src++;
//   }
//   return dest;
// }

// int memcmp(const void *dest, const void *src, size_t n) {
//   assert(dest != NULL && src != NULL && n > 0);
//   const char *pdest = (char*)dest;
//   const char *psrc = (char*)src;
//   while(*pdest == *psrc && --n > 0) {
//     pdest++;
//     psrc++;
//   }
//   int a = *pdest - *psrc;
//   if(a > 0) { return 1; }
//   else if(a < 0) { return -1; }
//   else { return 0; }
//   return a;
// }

// #endif
#include <klib.h>
#include <klib-macros.h>
#include <stdint.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

size_t strlen(const char *s) {
  // panic("Not implemented");
  size_t len = 0;
  while (s[len] != '\0') len++;
  return len;
}

char *strcpy(char *dst, const char *src) {
  // panic("Not implemented");
  size_t i = 0;
  while (src[i] != '\0') {
    dst[i] = src[i];
    i++;
  }
  dst[i] = '\0';
  return dst;
}

char *strncpy(char *dst, const char *src, size_t n) {
  // panic("Not implemented");
  size_t p = 0;
  while(src[p] != '\0' && p < n) {
    dst[p] = src[p];
    p++;
  }
  return dst;
}

char *strcat(char *dst, const char *src) {
  // panic("Not implemented");
  size_t i = strlen(dst), j = 0;
  while (src[j] != '\0') {
    dst[i] = src[j];
    i++;
    j++;
  }
  return dst;
}

int strcmp(const char *s1, const char *s2) {
  // panic("Not implemented");
  size_t i = 0;
  while (s1[i] != '\0' && s2[i] != '\0') {
    if (s1[i] == s2[i]) i++;
    else return s1[i] - s2[i];
  }
  if (s1[i] == '\0' && s2[i] == '\0') return 0;
  else if (s1[i] == '\0') return -1;
  else return 1;
}

int strncmp(const char *s1, const char *s2, size_t n) {
  // panic("Not implemented");
  size_t i = 0;
  while (s1[i] != '\0' && s2[i] != '\0' && i < n) {
    if (s1[i] == s2[i]) i++;
    else return s1[i] - s2[i];
  }
  if (i == n) return 0;
  if (s1[i] == '\0' && s2[i] == '\0') return 0;
  else if (s1[i] == '\0') return -1;
  else return 1;
}

void *memset(void *s, int c, size_t n) {
  // panic("Not implemented");
  size_t i = 0;
  for (i = 0; i < n && *((char *)s + i) != '\0'; i++) {
    *((char *)s + i) = c;
  }
  return s;
}

void *memmove(void *dst, const void *src, size_t n) {
  // panic("Not implemented");
  if(dst < src || dst >= src + n) memcpy(dst, src, n);
  else {
    while(n--){
      *((char*)dst + n) = *((char*)src + n);
    }
  }
  return dst;
}

void *memcpy(void *out, const void *in, size_t n) {
  // panic("Not implemented");
  size_t p = 0;
  while(p < n){
    *((char*)out + p) = *((char*)in + p);
    p++;
  }
  return out;
}

int memcmp(const void *s1, const void *s2, size_t n) {
  // panic("Not implemented");
  size_t i = 0;
  while (*((char *)s1 + i) != '\0' && *((char *)s2 + i) != '\0' && i < n) {
    if (*((char *)s1 + i) == *((char *)s2 + i)) i++;
    else return *((char *)s1 + i) - *((char *)s2 + i);
  }
  if (i == n) return 0;
  if (*((char *)s1 + i) == '\0' && *((char *)s2 + i) == '\0') return 0;
  else if (*((char *)s1 + i) == '\0') return -1;
  else return 1;
}

#endif