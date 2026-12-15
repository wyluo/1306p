/***************************************************************************
 *
 * Copyright 2015-2026 BES.
 * All rights reserved. All unpublished rights reserved.
 *
 * No part of this work may be used or reproduced in any form or by any
 * means, or stored in a database or retrieval system, without prior written
 * permission of BES.
 *
 * Use of this work is governed by a license granted by BES.
 * This work contains confidential and proprietary information of
 * BES. which is protected by copyright, trade secret,
 * trademark and other intellectual property rights.
 *
 ****************************************************************************/

#ifndef __BESNET_BASE_LAYER_HPP__
#define __BESNET_BASE_LAYER_HPP__

#include <stdlib.h>
#include "besnet_common.hpp"
#include "custom_allocator.h"

namespace besnet {
namespace layer {

class BesnetBaseLayer {
public:
    BesnetBaseLayer()  = default;
    virtual ~BesnetBaseLayer() = default;

    virtual besnet_status forward(besnet_state *state) = 0;

    // allocator versions
    void *operator new(size_t size, custom_allocator *allocator) {
        return allocator->malloc(size);
    }

    void *operator new[](size_t size, custom_allocator *allocator) {
        return allocator->malloc(size);
    }

    void operator delete(void *ptr, custom_allocator *allocator) {
        allocator->free(ptr);
    }

    void operator delete[](void *ptr, custom_allocator *allocator) {
        allocator->free(ptr);
    }

    // heap versions
    void *operator new(size_t size) {
        return malloc(size);
    }

    void *operator new[](size_t size) {
        return malloc(size);
    }

    void operator delete(void *ptr) {
        free(ptr);
    }

    void operator delete[](void *ptr) {
        free(ptr);
    }
};

}  // namespace layer
}  // namespace besnet

#endif  // __BESNET_BASE_LAYER_HPP__
