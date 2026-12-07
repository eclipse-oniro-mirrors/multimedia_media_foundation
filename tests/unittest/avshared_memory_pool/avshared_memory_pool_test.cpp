/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <atomic>
#include <chrono>
#include <gtest/gtest.h>
#include <thread>
#include "common/avsharedmemorypool.h"
#include "buffer/avsharedmemorybase.h"

using namespace testing::ext;
using namespace OHOS::Media;

namespace {
const std::string DUMP_PARAM = "w";
const std::string DUMP_FILE_NAME = "DumpBufferTest.es";
constexpr int32_t TEST_POOL_MEM_SIZE = 1024;
constexpr int32_t TEST_POOL_ACQUIRE_SIZE = 512;
constexpr int32_t TEST_POOL_SMALL_ACQUIRE_SIZE = 100;
constexpr int32_t TEST_POOL_LARGE_ACQUIRE_SIZE = 200;
constexpr int32_t TEST_POOL_OVERSIZED_ACQUIRE = 2048;
constexpr int32_t TEST_POOL_MAX_MEM_SIZE = 100 * 1024 * 1024; // same as MAX_MEM_SIZE in source
constexpr uint32_t TEST_POOL_MAX_MEM_CNT = 10 * 1024;         // same as MAX_MEM_CNT in source
}

namespace OHOS {
namespace Media {
class AVSharedMemoryPoolTest : public testing::Test {
public:
    static void SetUpTestCase(void) {};
    static void TearDownTestCase(void) {};
    void SetUp(void) {};
    void TearDown(void) {};
};

/**
 * @tc.name: ReleaseMemory
 * @tc.desc: ReleaseMemory
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, ReleaseMemory, TestSize.Level1)
{
    int32_t size = 0;
    std::shared_ptr<AVSharedMemoryPool> pool = std::make_shared<AVSharedMemoryPool>("releaseMemory");
    AVSharedMemory *memory = nullptr;
    pool->ReleaseMemory(memory);
    bool result = pool->DoAcquireMemory(size, &memory);
    EXPECT_EQ(true, result);
}

/**
 * @tc.name: DoAcquireMemory
 * @tc.desc: DoAcquireMemory
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, DoAcquireMemory, TestSize.Level1)
{
    int32_t size = 0;
    std::shared_ptr<AVSharedMemoryPool> pool = std::make_shared<AVSharedMemoryPool>("doAcquireMemory");
    AVSharedMemory *memory = nullptr;
    bool result = pool->DoAcquireMemory(size, &memory);
    EXPECT_EQ(true, result);
}

/**
 * @tc.name: CheckSize
 * @tc.desc: CheckSize
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, CheckSize, TestSize.Level1)
{
    std::shared_ptr<AVSharedMemoryPool> pool = std::make_shared<AVSharedMemoryPool>("checkSize");
    EXPECT_EQ(false, pool->CheckSize(-2));
    EXPECT_EQ(false, pool->CheckSize(1));
    EXPECT_TRUE(pool->CheckSize(-1));
}

/**
 * @tc.name: AcquireMemory
 * @tc.desc: AcquireMemory
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory, TestSize.Level1)
{
    int32_t size = 0;
    bool blocking = true;
    std::shared_ptr<AVSharedMemoryPool> pool = std::make_shared<AVSharedMemoryPool>("acquireMemory");
    pool->SetNonBlocking(true);
    std::shared_ptr<AVSharedMemory> memory = pool->AcquireMemory(size, blocking);
    EXPECT_TRUE(memory == nullptr);
    pool->SetNonBlocking(false);
    std::shared_ptr<AVSharedMemory> memory1 = pool->AcquireMemory(size, blocking);
    EXPECT_TRUE(memory1 == nullptr);
}

/**
 * @tc.name: Init_001
 * @tc.desc: Test Init with a valid option preallocates memories and acquisition succeeds
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, Init_001, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.preAllocMemCnt = 2;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 4;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("initSuccess");
    EXPECT_EQ(0, pool->Init(option));
    auto memory = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    EXPECT_TRUE(memory != nullptr);
}

/**
 * @tc.name: Init_002
 * @tc.desc: Test Init twice returns failure on the second call
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, Init_002, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("initTwice");
    EXPECT_EQ(0, pool->Init(option));
    EXPECT_EQ(-1, pool->Init(option));
}

/**
 * @tc.name: Init_003
 * @tc.desc: Test Init with invalid memSize or maxMemCnt returns failure
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, Init_003, TestSize.Level1)
{
    auto pool = std::make_shared<AVSharedMemoryPool>("initInvalidOption");

    AVSharedMemoryPool::InitializeOption oversizedMemSizeOption;
    oversizedMemSizeOption.memSize = TEST_POOL_MAX_MEM_SIZE;
    oversizedMemSizeOption.maxMemCnt = 1;
    EXPECT_EQ(-1, pool->Init(oversizedMemSizeOption));

    AVSharedMemoryPool::InitializeOption zeroMemCntOption;
    zeroMemCntOption.memSize = TEST_POOL_MEM_SIZE;
    zeroMemCntOption.maxMemCnt = 0;
    EXPECT_EQ(-1, pool->Init(zeroMemCntOption));

    AVSharedMemoryPool::InitializeOption oversizedMemCntOption;
    oversizedMemCntOption.memSize = TEST_POOL_MEM_SIZE;
    oversizedMemCntOption.maxMemCnt = TEST_POOL_MAX_MEM_CNT + 1;
    EXPECT_EQ(-1, pool->Init(oversizedMemCntOption));
}

/**
 * @tc.name: AcquireAndRelease_001
 * @tc.desc: Test acquisition reuses preallocated idle memory, allocates a new memory when
 *           the idle list is exhausted, and released memories go back to the idle list
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireAndRelease_001, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.preAllocMemCnt = 1;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 2;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("acquireAndRelease");
    EXPECT_EQ(0, pool->Init(option));

    auto memory1 = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory1 != nullptr);
    auto memory2 = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory2 != nullptr);
    EXPECT_TRUE(memory1.get() != memory2.get());

    AVSharedMemory *rawMemory1 = memory1.get();
    AVSharedMemory *rawMemory2 = memory2.get();
    memory2.reset();
    memory1.reset();

    auto memory3 = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory3 != nullptr);
    EXPECT_TRUE(memory3.get() == rawMemory2);
    auto memory4 = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory4 != nullptr);
    EXPECT_TRUE(memory4.get() == rawMemory1);
}

/**
 * @tc.name: AcquireAndRelease_002
 * @tc.desc: Test a non-fixed-size pool frees the smallest idle memory and reallocates when
 *           no idle memory satisfies the requested size, and returns nullptr when the pool
 *           is full with no idle memory
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireAndRelease_002, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("nonFixedSizePool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory1 = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory1 != nullptr);
    EXPECT_EQ(TEST_POOL_SMALL_ACQUIRE_SIZE, memory1->GetSize());

    memory1.reset();
    auto memory2 = pool->AcquireMemory(TEST_POOL_LARGE_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory2 != nullptr);
    EXPECT_EQ(TEST_POOL_LARGE_ACQUIRE_SIZE, memory2->GetSize());

    auto memory3 = pool->AcquireMemory(TEST_POOL_MEM_SIZE, false);
    EXPECT_TRUE(memory3 == nullptr);
}

/**
 * @tc.name: AcquireAndRelease_003
 * @tc.desc: Test a fixed-size pool always allocates the configured size, rejects oversized
 *           requests, and returns nullptr when the pool is full; size -1 uses the pool size
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireAndRelease_003, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = true;
    auto pool = std::make_shared<AVSharedMemoryPool>("fixedSizePool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);
    EXPECT_EQ(TEST_POOL_MEM_SIZE, memory->GetSize());

    auto oversizedMemory = pool->AcquireMemory(TEST_POOL_OVERSIZED_ACQUIRE, false);
    EXPECT_TRUE(oversizedMemory == nullptr);

    auto fullMemory = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    EXPECT_TRUE(fullMemory == nullptr);

    memory.reset();
    auto defaultSizedMemory = pool->AcquireMemory(-1, false);
    ASSERT_TRUE(defaultSizedMemory != nullptr);
    EXPECT_EQ(TEST_POOL_MEM_SIZE, defaultSizedMemory->GetSize());
}

/**
 * @tc.name: CheckSize_002
 * @tc.desc: Test CheckSize on a non-fixed-size pool rejects size -1 and non-positive sizes
 *           and accepts a valid size
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, CheckSize_002, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("checkSizeNonFixed");
    EXPECT_EQ(0, pool->Init(option));
    EXPECT_FALSE(pool->CheckSize(-1));
    EXPECT_FALSE(pool->CheckSize(0));
    EXPECT_TRUE(pool->CheckSize(TEST_POOL_ACQUIRE_SIZE));
}

/**
 * @tc.name: ReleaseMemory_002
 * @tc.desc: Test ReleaseMemory deletes a memory not managed by this pool
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, ReleaseMemory_002, TestSize.Level1)
{
    auto pool = std::make_shared<AVSharedMemoryPool>("releaseUnmanaged");
    AVSharedMemory *memory = pool->AllocMemory(TEST_POOL_SMALL_ACQUIRE_SIZE);
    ASSERT_TRUE(memory != nullptr);
    pool->ReleaseMemory(memory);
}

/**
 * @tc.name: AcquireMemory_Notifier_001
 * @tc.desc: Test the notifier is invoked when a memory is released back to the pool
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory_Notifier_001, TestSize.Level1)
{
    std::atomic<bool> notified = false;
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    option.notifier = [&notified]() { notified = true; };
    auto pool = std::make_shared<AVSharedMemoryPool>("notifierPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);
    EXPECT_FALSE(notified);
    memory.reset();
    EXPECT_TRUE(notified);
}

/**
 * @tc.name: AcquireMemory_Blocking_001
 * @tc.desc: Test a blocking acquisition is woken up when another memory is released
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory_Blocking_001, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("blockingPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);

    std::shared_ptr<AVSharedMemory> blockedMemory = nullptr;
    std::thread waiter([&pool, &blockedMemory]() {
        blockedMemory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, true);
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    memory.reset();
    waiter.join();
    ASSERT_TRUE(blockedMemory != nullptr);
    EXPECT_EQ(TEST_POOL_SMALL_ACQUIRE_SIZE, blockedMemory->GetSize());
}

/**
 * @tc.name: Reset_001
 * @tc.desc: Test Reset releases idle memories and the pool can be initialized again
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, Reset_001, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 2;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("resetPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);
    memory.reset();

    pool->Reset();
    EXPECT_EQ(0, pool->Init(option));
    auto memoryAfterReset = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memoryAfterReset != nullptr);
    EXPECT_EQ(TEST_POOL_ACQUIRE_SIZE, memoryAfterReset->GetSize());
}

/**
 * @tc.name: Init_004
 * @tc.desc: Test Init fails when preallocating a memory with an invalid size
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, Init_004, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.preAllocMemCnt = 1;
    option.memSize = -1; // AVSharedMemoryBase::Init rejects non-positive sizes
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("initAllocFail");
    EXPECT_EQ(-1, pool->Init(option));
}

/**
 * @tc.name: DoAcquireMemory_003
 * @tc.desc: Test DoAcquireMemory returns false when allocating a memory with an
 *           invalid size fails
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, DoAcquireMemory_003, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 2;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("doAcquireAllocFail");
    EXPECT_EQ(0, pool->Init(option));

    AVSharedMemory *memory = nullptr;
    EXPECT_FALSE(pool->DoAcquireMemory(-1, &memory));
    EXPECT_TRUE(memory == nullptr);
}

/**
 * @tc.name: AcquireMemory_InvalidPool_001
 * @tc.desc: Test a fixed-size pool with an invalid memSize fails acquisition through
 *           the allocation failure path
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory_InvalidPool_001, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = -1;
    option.maxMemCnt = 1;
    option.enableFixedSize = true;
    auto pool = std::make_shared<AVSharedMemoryPool>("invalidFixedPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(-1, true);
    EXPECT_TRUE(memory == nullptr);
}

/**
 * @tc.name: AcquireMemory_DeletedPool_001
 * @tc.desc: Test releasing a memory after the pool is destroyed deletes the memory
 *           through the expired weak reference path
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory_DeletedPool_001, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("deletedPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);
    pool.reset();
    memory.reset();
}

/**
 * @tc.name: AcquireMemory_Blocking_002
 * @tc.desc: Test a blocking acquisition is woken up with nullptr when the pool is reset
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory_Blocking_002, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("resetWakeupPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);

    std::shared_ptr<AVSharedMemory> blockedMemory = nullptr;
    std::thread waiter([&pool, &blockedMemory]() {
        blockedMemory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, true);
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    pool->Reset();
    waiter.join();
    EXPECT_TRUE(blockedMemory == nullptr);
}

/**
 * @tc.name: AcquireMemory_Blocking_003
 * @tc.desc: Test a blocking acquisition is woken up with nullptr when the pool switches
 *           to non-blocking mode, and a subsequent blocking acquisition on a full
 *           non-blocking pool returns nullptr immediately
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireMemory_Blocking_003, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 1;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("nonBlockingWakeupPool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory != nullptr);

    std::shared_ptr<AVSharedMemory> blockedMemory = nullptr;
    std::thread waiter([&pool, &blockedMemory]() {
        blockedMemory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, true);
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    pool->SetNonBlocking(true);
    waiter.join();
    EXPECT_TRUE(blockedMemory == nullptr);

    auto forcedMemory = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, true);
    EXPECT_TRUE(forcedMemory == nullptr);
    pool->SetNonBlocking(false);
}

/**
 * @tc.name: AcquireAndRelease_004
 * @tc.desc: Test a non-fixed-size pool frees the smallest idle memory when the pool is
 *           full and multiple idle memories are all smaller than the requested size
 * @tc.type: FUNC
 */
HWTEST_F(AVSharedMemoryPoolTest, AcquireAndRelease_004, TestSize.Level1)
{
    AVSharedMemoryPool::InitializeOption option;
    option.memSize = TEST_POOL_MEM_SIZE;
    option.maxMemCnt = 2;
    option.enableFixedSize = false;
    auto pool = std::make_shared<AVSharedMemoryPool>("multiIdlePool");
    EXPECT_EQ(0, pool->Init(option));

    auto memory1 = pool->AcquireMemory(TEST_POOL_SMALL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory1 != nullptr);
    EXPECT_EQ(TEST_POOL_SMALL_ACQUIRE_SIZE, memory1->GetSize());
    auto memory2 = pool->AcquireMemory(TEST_POOL_LARGE_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory2 != nullptr);
    EXPECT_EQ(TEST_POOL_LARGE_ACQUIRE_SIZE, memory2->GetSize());

    memory1.reset();
    memory2.reset();

    auto memory3 = pool->AcquireMemory(TEST_POOL_ACQUIRE_SIZE, false);
    ASSERT_TRUE(memory3 != nullptr);
    EXPECT_EQ(TEST_POOL_ACQUIRE_SIZE, memory3->GetSize());
}


} // namespace Media
} // namespace OHOS
