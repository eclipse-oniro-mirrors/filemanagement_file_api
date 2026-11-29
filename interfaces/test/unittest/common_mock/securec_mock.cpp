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

#include "securec_mock.h"

#include <dlfcn.h>
#include <errno.h>

namespace OHOS::FileManagement::ModuleFileIO::Test {

thread_local std::shared_ptr<SecurecMock> SecurecMock::securecMock = nullptr;
thread_local bool SecurecMock::mockable = false;

std::shared_ptr<SecurecMock> SecurecMock::GetMock()
{
    if (securecMock == nullptr) {
        securecMock = std::make_shared<SecurecMock>();
        // Default to the real strncpy_s so callers without an explicit
        // expectation keep the real securec behavior; tests override it via
        // EXPECT_CALL when a failure return value is needed.
        ON_CALL(*securecMock, strncpy_s(testing::_, testing::_, testing::_, testing::_))
            .WillByDefault(testing::Invoke(SecurecMock::InvokeRealStrncpyS));
    }
    return securecMock;
}

void SecurecMock::EnableMock()
{
    mockable = true;
}

void SecurecMock::DisableMock()
{
    securecMock = nullptr;
    mockable = false;
}

bool SecurecMock::IsMockable()
{
    return mockable;
}

errno_t SecurecMock::InvokeRealStrncpyS(char *strDest, size_t destMax, const char *strSrc, size_t count)
{
    static errno_t (*realStrncpyS)(char *, size_t, const char *, size_t) = []() {
        auto func = (errno_t (*)(char *, size_t, const char *, size_t))dlsym(RTLD_NEXT, "strncpy_s");
        if (!func) {
            GTEST_LOG_(ERROR) << "Failed to resolve real strncpy_s: " << dlerror();
        }
        return func;
    }();

    if (!realStrncpyS) {
        return EINVAL;
    }

    return realStrncpyS(strDest, destMax, strSrc, count);
}

} // namespace OHOS::FileManagement::ModuleFileIO::Test

#ifdef __cplusplus
using SecurecMock = OHOS::FileManagement::ModuleFileIO::Test::SecurecMock;

extern "C" {
errno_t strncpy_s(char *strDest, size_t destMax, const char *strSrc, size_t count)
{
    if (SecurecMock::IsMockable()) {
        return SecurecMock::GetMock()->strncpy_s(strDest, destMax, strSrc, count);
    }

    return SecurecMock::InvokeRealStrncpyS(strDest, destMax, strSrc, count);
}
} // extern "C"
#endif
