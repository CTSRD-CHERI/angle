//
// Copyright 2017 The ANGLE Project Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
//
// aligned_memory_unittests: Tests for the aligned memory allocator.
//   Tests copied from Chrome: src/base/memory/aligned_memory_unittests.cc.
//

#include "common/aligned_memory.h"

#include <cstddef>
#include <cstdint>

#include "gtest/gtest.h"

#define EXPECT_ALIGNED(ptr, align) EXPECT_EQ(0u, reinterpret_cast<uintptr_t>(ptr) & (align - 1))

namespace angle
{

// Test that dynamic allocation works as expected.
TEST(AlignedMemoryTest, DynamicAllocation)
{
    constexpr size_t kAlignments[] = {8, 16, 256, 4096};
    for (size_t alignment : kAlignments)
    {
#if defined(__CHERI_PURE_CAPABILITY__)
        if (alignment < alignof(std::max_align_t))
        {
            continue;
        }
#endif
        void *p = AlignedAlloc(8, alignment);
        ASSERT_NE(nullptr, p) << "alignment = " << alignment;
        EXPECT_ALIGNED(p, alignment) << "alignment = " << alignment;
        AlignedFree(p);
    }
}

}  // namespace angle
