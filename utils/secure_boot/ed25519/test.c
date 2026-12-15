/***************************************************************************
 *
 * Software License for BES Modified Version of ED25519 Library
 *
 * Copyright 2015-2019 BES
 * Copyright (c) 2015 Orson Peters <orsonpeters@gmail.com>.
 *
 ****************************************************************************/
//#include <stdlib.h>
#include <stdio.h>
#include <string.h>
//#include <time.h>

/* #define ED25519_DLL */
#include "src/ed25519.h"

#include "src/ge.h"
#include "src/sc.h"

const unsigned char public_key[32] = {
  0x26, 0x4c, 0x68, 0x28, 0x70, 0xa6, 0x6f, 0x5c,
  0x64, 0x23, 0x6f, 0x2b, 0x5a, 0xb4, 0x6a, 0x72,
  0x1e, 0x76, 0xbc, 0xa3, 0x94, 0x46, 0x9a, 0xcb,
  0xb5, 0xe6, 0x47, 0xd3, 0xa2, 0xe5, 0x1a, 0xfc
};

const unsigned char private_key[64] = {
  0xa8, 0xd0, 0xed, 0xc8, 0x2d, 0x7f, 0xa2, 0xc4,
  0x62, 0xe2, 0xa4, 0x21, 0x76, 0xf2, 0xa9, 0xbb,
  0x52, 0x0c, 0x1f, 0xf2, 0x97, 0xae, 0x14, 0x7a,
  0x9b, 0xbc, 0x05, 0x70, 0x94, 0x43, 0x8d, 0x67,
  0xe7, 0x94, 0xfd, 0xbe, 0x31, 0x19, 0x1a, 0x75,
  0x3c, 0x28, 0x81, 0x38, 0x42, 0x7a, 0x04, 0x74,
  0xf9, 0xee, 0xca, 0xc8, 0xb3, 0x4b, 0xc2, 0x59,
  0xfc, 0x01, 0x99, 0x61, 0x62, 0xb6, 0x7b, 0x70
};


int test(void) {
    //unsigned char public_key[32], private_key[64], seed[32], scalar[32];
    //unsigned char other_public_key[32], other_private_key[64];
    //unsigned char shared_secret[32], other_shared_secret[32];
    unsigned char signature[64];

    //clock_t start;
    //clock_t end;
    //int i;

    const unsigned char message[] = "Hello, world!";
    const int message_len = strlen((char*) message);

#if 0
    /* create a random seed, and a keypair out of that seed */
    ed25519_create_seed(seed);
    ed25519_create_keypair(public_key, private_key, seed);
#endif

    /* create signature on the message with the keypair */
    ed25519_sign(signature, message, message_len, public_key, private_key);

    /* verify the signature */
    if (ed25519_verify(0, signature, message, message_len, public_key)) {
        printf("valid signature\n");
    } else {
        printf("invalid signature\n");
    }

#if 0
    /* create scalar and add it to the keypair */
    ed25519_create_seed(scalar);
    ed25519_add_scalar(public_key, private_key, scalar);

    /* create signature with the new keypair */
    ed25519_sign(signature, message, message_len, public_key, private_key);

    /* verify the signature with the new keypair */
    if (ed25519_verify(0, signature, message, message_len, public_key)) {
        printf("valid signature\n");
    } else {
        printf("invalid signature\n");
    }

    /* make a slight adjustment and verify again */
    signature[44] ^= 0x10;
    if (ed25519_verify(0, signature, message, message_len, public_key)) {
        printf("did not detect signature change\n");
    } else {
        printf("correctly detected signature change\n");
    }

    /* generate two keypairs for testing key exchange */
    ed25519_create_seed(seed);
    ed25519_create_keypair(public_key, private_key, seed);
    ed25519_create_seed(seed);
    ed25519_create_keypair(other_public_key, other_private_key, seed);

    /* create two shared secrets - from both perspectives - and check if they're equal */
    ed25519_key_exchange(shared_secret, other_public_key, private_key);
    ed25519_key_exchange(other_shared_secret, public_key, other_private_key);

    for (i = 0; i < 32; ++i) {
        if (shared_secret[i] != other_shared_secret[i]) {
            printf("key exchange was incorrect\n");
            break;
        }
    }

    if (i == 32) {
        printf("key exchange was correct\n");
    }

    /* test performance */
    printf("testing seed generation performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_create_seed(seed);
    }
    end = clock();

    printf("%fus per seed\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);


    printf("testing key generation performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_create_keypair(public_key, private_key, seed);
    }
    end = clock();

    printf("%fus per keypair\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);

    printf("testing sign performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_sign(signature, message, message_len, public_key, private_key);
    }
    end = clock();

    printf("%fus per signature\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);

    printf("testing verify performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_verify(0, signature, message, message_len, public_key);
    }
    end = clock();

    printf("%fus per signature\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);


    printf("testing keypair scalar addition performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_add_scalar(public_key, private_key, scalar);
    }
    end = clock();

    printf("%fus per keypair\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);

    printf("testing public key scalar addition performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_add_scalar(public_key, NULL, scalar);
    }
    end = clock();

    printf("%fus per key\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);

    printf("testing key exchange performance: ");
    start = clock();
    for (i = 0; i < 10000; ++i) {
        ed25519_key_exchange(shared_secret, other_public_key, private_key);
    }
    end = clock();

    printf("%fus per shared secret\n", ((double) ((end - start) * 1000)) / CLOCKS_PER_SEC / i * 1000);
#endif

    return 0;
}
