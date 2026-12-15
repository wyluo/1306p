/***************************************************************************
 *
 * Copyright 2015-2024 BES.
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

#include "besnet_common.hpp"
#include "custom_allocator.h"

namespace besnet
{
class BesnetBaseLayer
{
public:

    ~BesnetBaseLayer() {};

    virtual void create(BesnetDataParams *netState) {};

    virtual void forward(NetworkState *netState) {};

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
};

}

#endif
