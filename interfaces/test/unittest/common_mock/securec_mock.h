/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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

#ifndef INTERFACES_TEST_UNITTEST_COMMON_MOCK_SECUREC_MOCK_H
#define INTERFACES_TEST_UNITTEST_COMMON_MOCK_SECUREC_MOCK_H

#include <memory>
#include <securec.h>

#include <gmock/gmock.h>

namespace OHOS::FileManagement::ModuleFileIO::Test {

class ISecurecMock {
public:
    virtual ~ISecurecMock() = default;
    // CC-OFFNXT(G.FUN.01-CPP) Signature mirrors the fixed securec ABI for transparent mocking.
    virtual errno_t strncpy_s(char *strDest, size_t destMax, const char *strSrc, size_t count) = 0;
};

class SecurecMock : public ISecurecMock {
public:
    MOCK_METHOD(errno_t, strncpy_s, (char *, size_t, const char *, size_t), (override));

public:
    static std::shared_ptr<SecurecMock> GetMock();
    static void EnableMock();
    static void DisableMock();
    static bool IsMockable();
    // Invokes the real (dlsym-resolved) strncpy_s; installed as the default
    // mock action so that unmocked calls keep the real securec behavior.
    static errno_t InvokeRealStrncpyS(char *strDest, size_t destMax, const char *strSrc, size_t count);

private:
    static thread_local std::shared_ptr<SecurecMock> securecMock;
    static thread_local bool mockable;
};

} // namespace OHOS::FileManagement::ModuleFileIO::Test
#endif // INTERFACES_TEST_UNITTEST_COMMON_MOCK_SECUREC_MOCK_H
