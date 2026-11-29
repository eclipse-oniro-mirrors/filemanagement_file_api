/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "lstat.h"

#include <fcntl.h>
#include <gtest/gtest.h>
#include <securec.h>
#include <sys/prctl.h>

#include "libn_mock.h"
#include "securec_mock.h"
#include "stat_entity.h"
#include "uv_fs_mock.h"

namespace OHOS {
namespace FileManagement {
namespace ModuleFileIO {
namespace Test {
using namespace std;
using namespace std::filesystem;
using namespace OHOS::FileManagement::ModuleFileIO;

class LstatMockTest : public testing::Test {
public:
    static void SetUpTestSuite(void);
    static void TearDownTestSuite(void);
    void SetUp();
    void TearDown();
};

void LstatMockTest::SetUpTestSuite(void)
{
    GTEST_LOG_(INFO) << "SetUpTestSuite";
    prctl(PR_SET_NAME, "LstatMockTest");
    LibnMock::EnableMock();
    UvFsMock::EnableMock();
    SecurecMock::EnableMock();
}

void LstatMockTest::TearDownTestSuite(void)
{
    SecurecMock::DisableMock();
    UvFsMock::DisableMock();
    LibnMock::DisableMock();
    GTEST_LOG_(INFO) << "TearDownTestSuite";
}

void LstatMockTest::SetUp(void)
{
    GTEST_LOG_(INFO) << "SetUp";
}

void LstatMockTest::TearDown(void)
{
    LibnMock::GetMock()->ResetErrState();
    GTEST_LOG_(INFO) << "TearDown";
}

/**
 * @tc.name: LstatMockTest_Sync_001
 * @tc.desc: Test function of Lstat::Sync interface with URI parameter for FAILURE when uv_fs_lstat fails.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_001, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_001";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    napi_value val = reinterpret_cast<napi_value>(0x1000);
    NVal myOp(env, val);
    const char *testUri = "file://com.example.statsupporturi/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    tuple<bool, unique_ptr<char[]>, size_t> uriPathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testUri) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testUri) + 1, testUri, strlen(testUri));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(uriPathResult))));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_)).WillOnce(testing::Return(-1));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Sync(env, info);
    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    libnMock->VerifyAndClearErr(13900001, "Operation not permitted");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_001";
}

/**
 * @tc.name: LstatMockTest_Sync_002
 * @tc.desc: Test function of Lstat::Sync interface with sandbox path for FAILURE when uv_fs_lstat fails.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_002, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_002";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    napi_value val = reinterpret_cast<napi_value>(0x1000);
    NVal myOp(env, val);
    const char *testUri = "/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    tuple<bool, unique_ptr<char[]>, size_t> uriPathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testUri) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testUri) + 1, testUri, strlen(testUri));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(uriPathResult))));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_)).WillOnce(testing::Return(-1));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Sync(env, info);
    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    libnMock->VerifyAndClearErr(13900001, "Operation not permitted");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_002";
}

/**
 * @tc.name: LstatMockTest_Sync_003
 * @tc.desc: Test function of Lstat::Sync interface for FAILURE when URI path is unsupported.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_003, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_003";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    napi_value val = reinterpret_cast<napi_value>(0x1000);
    NVal myOp(env, val);

    const char *testUri = "datashare://com.example.statsupporturi/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    tuple<bool, unique_ptr<char[]>, size_t> uriPathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testUri) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testUri) + 1, testUri, strlen(testUri));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(uriPathResult))));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_)).WillOnce(testing::Return(-1));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Sync(env, info);
    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    libnMock->VerifyAndClearErr(13900001, "Operation not permitted");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_003";
}

/**
 * @tc.name: LstatMockTest_Sync_004
 * @tc.desc: Test function of Lstat::Sync interface for FAILURE when InitArgs fails.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_004, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_004";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);

    auto libnMock = LibnMock::GetMock();
    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(false));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Sync(env, info);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    libnMock->VerifyAndClearErr(13900020, "Invalid argument");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_004";
}

/**
 * @tc.name: LstatMockTest_Sync_005
 * @tc.desc: Test function of Lstat::Sync interface for FAILURE when path is invalid.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_005, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_005";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    tuple<bool, std::unique_ptr<char[]>, size_t> badRes = { false, nullptr, 0 };

    auto libnMock = LibnMock::GetMock();
    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(move(badRes)));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Sync(env, info);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    libnMock->VerifyAndClearErr(13900020, "Invalid argument");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_005";
}

/**
 * @tc.name: LstatMockTest_Sync_006
 * @tc.desc: Test function of Lstat::Sync interface for SUCCESS when uv_fs_lstat succeeds.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_006, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_006";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    napi_value val = reinterpret_cast<napi_value>(0x2000);
    const char *testPath = "/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    tuple<bool, unique_ptr<char[]>, size_t> pathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testPath) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testPath) + 1, testPath, strlen(testPath));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };
    StatEntity entity;

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(pathResult))));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_))
        .WillOnce(testing::Invoke([](uv_loop_t *, uv_fs_t *req, const char *, uv_fs_cb) {
            req->statbuf.st_blocks = 8;
            return 0;
        }));
    EXPECT_CALL(*uvMock, uv_fs_req_cleanup(testing::_));
    EXPECT_CALL(*libnMock, InstantiateClass(testing::_, testing::_, testing::_)).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, napi_unwrap(testing::_, testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgPointee<2>(static_cast<void *>(&entity)), testing::Return(napi_ok)));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(0);

    auto stat = Lstat::Sync(env, info);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    EXPECT_NE(stat, nullptr);
    EXPECT_EQ(entity.stat_.st_blocks, 8);
    EXPECT_NE(entity.fileInfo_, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_006";
}

/**
 * @tc.name: LstatMockTest_Sync_007
 * @tc.desc: Test function of Lstat::Sync interface for FAILURE when copying file path fails.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Sync_007, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Sync_007";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    const char *testPath = "/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    auto securecMock = SecurecMock::GetMock();
    tuple<bool, unique_ptr<char[]>, size_t> pathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testPath) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testPath) + 1, testPath, strlen(testPath));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(pathResult))));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_)).WillOnce(testing::Return(0));
    EXPECT_CALL(*uvMock, uv_fs_req_cleanup(testing::_));
    EXPECT_CALL(*securecMock, strncpy_s(testing::_, testing::_, testing::_, testing::_))
        .WillOnce(testing::Return(EINVAL));
    EXPECT_CALL(*libnMock, InstantiateClass(testing::_, testing::_, testing::_)).Times(0);
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Sync(env, info);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    testing::Mock::VerifyAndClearExpectations(securecMock.get());
    libnMock->VerifyAndClearErr(13900011, "Out of memory");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Sync_007";
}

/**
 * @tc.name: LstatMockTest_Async_001
 * @tc.desc: Test function of Lstat::Async interface for FAILURE when creating fileInfo fails.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Async_001, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Async_001";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    const char *testPath = "/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto securecMock = SecurecMock::GetMock();
    tuple<bool, unique_ptr<char[]>, size_t> pathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testPath) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testPath) + 1, testPath, strlen(testPath));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>(), testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(pathResult))));
    EXPECT_CALL(*securecMock, strncpy_s(testing::_, testing::_, testing::_, testing::_))
        .WillOnce(testing::Return(EINVAL));
    EXPECT_CALL(*libnMock, napi_create_promise(testing::_, testing::_, testing::_)).Times(0);
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(1);

    auto stat = Lstat::Async(env, info);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(securecMock.get());
    libnMock->VerifyAndClearErr(13900011, "Out of memory");
    EXPECT_EQ(stat, nullptr);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Async_001";
}

/**
 * @tc.name: LstatMockTest_Async_002
 * @tc.desc: Test function of Lstat::Async interface for SUCCESS in promise form.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Async_002, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Async_002";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    napi_value val = reinterpret_cast<napi_value>(0x2000);
    const char *testPath = "/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    napi_async_execute_callback executeCb = nullptr;
    void *data = nullptr;
    tuple<bool, unique_ptr<char[]>, size_t> pathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testPath) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testPath) + 1, testPath, strlen(testPath));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>(), testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, GetArg(static_cast<size_t>(NARG_POS::FIRST))).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(pathResult))));
    EXPECT_CALL(*libnMock, GetThisVar()).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, GetArgc()).WillOnce(testing::Return(static_cast<size_t>(NARG_CNT::ONE)));
    EXPECT_CALL(*libnMock, napi_create_promise(testing::_, testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgPointee<1>(reinterpret_cast<napi_deferred>(0x3000)),
            testing::SetArgPointee<2>(val), testing::Return(napi_ok)));
    EXPECT_CALL(*libnMock, CreateUTF8String(testing::_, testing::_)).WillOnce(testing::Return(NVal { env, val }));
    EXPECT_CALL(*libnMock, napi_create_async_work(testing::_, testing::_, testing::_, testing::_, testing::_,
        testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SaveArg<3>(&executeCb), testing::SaveArg<5>(&data),
            testing::SetArgPointee<6>(reinterpret_cast<napi_async_work>(0x4000)),
            testing::Return(napi_ok)));
    EXPECT_CALL(*libnMock, napi_queue_async_work(testing::_, testing::_)).WillOnce(testing::Return(napi_ok));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_))
        .WillOnce(testing::Invoke([](uv_loop_t *, uv_fs_t *req, const char *, uv_fs_cb) {
            req->statbuf.st_blocks = 8;
            return 0;
        }));
    EXPECT_CALL(*uvMock, uv_fs_req_cleanup(testing::_));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(0);

    auto stat = Lstat::Async(env, info);

    // Drive the async work manually: run the execute trampoline so that LstatExec fills
    // arg->stat_ and arg->fileInfo_ for the promise context.
    ASSERT_NE(executeCb, nullptr);
    ASSERT_NE(data, nullptr);
    executeCb(env, data);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    EXPECT_NE(stat, nullptr);

    // Run the completion callback so that InstantiateStat transfers stat_ and fileInfo_
    // into the stat entity, then assert the async fileInfo propagation is covered.
    StatEntity entity;
    EXPECT_CALL(*libnMock, InstantiateClass(testing::_, testing::_, testing::_)).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, napi_unwrap(testing::_, testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgPointee<2>(static_cast<void *>(&entity)), testing::Return(napi_ok)));
    auto ctx = static_cast<LibN::NAsyncContext *>(data);
    ctx->cbComplete_(env, LibN::NError(LibN::ERRNO_NOERR));

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    EXPECT_NE(entity.fileInfo_, nullptr);
    EXPECT_EQ(entity.stat_.st_blocks, 8);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Async_002";
}

/**
 * @tc.name: LstatMockTest_Async_003
 * @tc.desc: Test function of Lstat::Async interface for SUCCESS in callback form.
 * @tc.size: MEDIUM
 * @tc.type: FUNC
 * @tc.level Level 1
 */
HWTEST_F(LstatMockTest, LstatMockTest_Async_003, testing::ext::TestSize.Level1)
{
    GTEST_LOG_(INFO) << "LstatMockTest-begin LstatMockTest_Async_003";
    napi_env env = reinterpret_cast<napi_env>(0x1000);
    napi_callback_info info = reinterpret_cast<napi_callback_info>(0x1000);
    napi_value val = reinterpret_cast<napi_value>(0x2000);
    napi_value cbVal = reinterpret_cast<napi_value>(0x5000);
    const char *testPath = "/data/storage/el2/base/files/test.txt";
    auto libnMock = LibnMock::GetMock();
    auto uvMock = UvFsMock::GetMock();
    napi_async_execute_callback executeCb = nullptr;
    void *data = nullptr;
    tuple<bool, unique_ptr<char[]>, size_t> pathResult = { true,
        [&]() -> unique_ptr<char[]> {
            auto ptr = make_unique<char[]>(strlen(testPath) + 1);
            auto ret = strncpy_s(ptr.get(), strlen(testPath) + 1, testPath, strlen(testPath));
            EXPECT_EQ(ret, EOK);
            return ptr;
        }(),
        1 };

    EXPECT_CALL(*libnMock, InitArgs(testing::A<size_t>(), testing::A<size_t>())).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, GetArg(static_cast<size_t>(NARG_POS::FIRST))).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, ToUTF8StringPath()).WillOnce(testing::Return(testing::ByMove(std::move(pathResult))));
    EXPECT_CALL(*libnMock, GetThisVar()).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, GetArgc()).WillOnce(testing::Return(static_cast<size_t>(NARG_CNT::TWO)));
    EXPECT_CALL(*libnMock, GetArg(static_cast<size_t>(NARG_POS::SECOND))).WillOnce(testing::Return(cbVal));
    EXPECT_CALL(*libnMock, napi_create_reference(testing::_, testing::_, testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgPointee<3>(reinterpret_cast<napi_ref>(0x6000)),
            testing::Return(napi_ok)));
    EXPECT_CALL(*libnMock, napi_get_reference_value(testing::_, testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgPointee<2>(cbVal), testing::Return(napi_ok)));
    EXPECT_CALL(*libnMock, TypeIs(napi_function)).WillOnce(testing::Return(true));
    EXPECT_CALL(*libnMock, CreateUTF8String(testing::_, testing::_)).WillOnce(testing::Return(NVal { env, val }));
    EXPECT_CALL(*libnMock, napi_create_async_work(testing::_, testing::_, testing::_, testing::_, testing::_,
        testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SaveArg<3>(&executeCb), testing::SaveArg<5>(&data),
            testing::SetArgPointee<6>(reinterpret_cast<napi_async_work>(0x7000)),
            testing::Return(napi_ok)));
    EXPECT_CALL(*libnMock, napi_queue_async_work(testing::_, testing::_)).WillOnce(testing::Return(napi_ok));
    EXPECT_CALL(*uvMock, uv_fs_lstat(testing::_, testing::_, testing::_, testing::_))
        .WillOnce(testing::Invoke([](uv_loop_t *, uv_fs_t *req, const char *, uv_fs_cb) {
            req->statbuf.st_blocks = 8;
            return 0;
        }));
    EXPECT_CALL(*uvMock, uv_fs_req_cleanup(testing::_));
    EXPECT_CALL(*libnMock, CreateUndefined(testing::_)).WillOnce(testing::Return(NVal { env, val }));
    EXPECT_CALL(*libnMock, ThrowErr(testing::_)).Times(0);

    auto stat = Lstat::Async(env, info);

    // Drive the async work manually: run the execute trampoline so that LstatExec fills
    // arg->stat_ and arg->fileInfo_ for the callback context.
    ASSERT_NE(executeCb, nullptr);
    ASSERT_NE(data, nullptr);
    executeCb(env, data);

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    testing::Mock::VerifyAndClearExpectations(uvMock.get());
    EXPECT_NE(stat, nullptr);

    // Run the completion callback so that InstantiateStat transfers stat_ and fileInfo_
    // into the stat entity, then assert the async fileInfo propagation is covered.
    StatEntity entity;
    EXPECT_CALL(*libnMock, InstantiateClass(testing::_, testing::_, testing::_)).WillOnce(testing::Return(val));
    EXPECT_CALL(*libnMock, napi_unwrap(testing::_, testing::_, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgPointee<2>(static_cast<void *>(&entity)), testing::Return(napi_ok)));
    auto ctx = static_cast<LibN::NAsyncContext *>(data);
    ctx->cbComplete_(env, LibN::NError(LibN::ERRNO_NOERR));

    testing::Mock::VerifyAndClearExpectations(libnMock.get());
    EXPECT_NE(entity.fileInfo_, nullptr);
    EXPECT_EQ(entity.stat_.st_blocks, 8);

    GTEST_LOG_(INFO) << "LstatMockTest-end LstatMockTest_Async_003";
}

} // namespace Test
} // namespace ModuleFileIO
} // namespace FileManagement
} // namespace OHOS