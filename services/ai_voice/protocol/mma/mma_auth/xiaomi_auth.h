#ifndef __UX_XM_AUTH_H__
#define __UX_XM_AUTH_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>

#define AUTH_SUCCESS 0
#define AUTH_FAIL 1
#define AUTH_VERSION 1
#define AUTH_TOTAL_LENGTH 16


typedef unsigned int size_t;

int get_random_auth_data(unsigned char* result);

//修改默认key。建议用默认值。暂时不开放修改
int set_link_key(const unsigned char* key);

int get_encrypted_auth_data(const unsigned char* random, unsigned char* result);

//libc 函数 默认调用libc函数,平台根据实际情况替换
void* __attribute__((weak)) xm_malloc(size_t __size);

void  __attribute__((weak)) xm_free(void* buf);

int __attribute__((weak)) xm_rand(void);
//xm_srand内部默认种子函数为time() 根据实际情况,可替换srand
void  __attribute__((weak)) xm_srand();

void* __attribute__((weak)) xm_memcpy(void* str1, const void* str2, size_t n);

void* __attribute__((weak)) xm_memset(void* str, int c, size_t n);

int __attribute__((weak)) xm_log(const char* format, ...);


#ifdef __cplusplus
}
#endif
#endif/* _UX_XM_AUTH_H_ */