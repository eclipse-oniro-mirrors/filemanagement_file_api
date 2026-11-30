/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#ifndef FILEMGMT_COMMON_PATH_UTILS_H
#define FILEMGMT_COMMON_PATH_UTILS_H

#include <cerrno>
#include <memory>
#include <string>

#include <securec.h>

#include "file_utils.h"

namespace OHOS::FileManagement {
// Copy path into a nothrow-allocated buffer shared by NAPI and ANI(core) paths.
// err is set to ENOMEM on allocation failure, or to the strncpy_s return code on
// copy failure; it is set to 0 on success.
inline std::unique_ptr<char[]> CreatePathChars(const std::string &path, int &err)
{
    auto pathChars = CreateUniquePtr<char[]>(path.length() + 1);
    if (pathChars == nullptr) {
        err = ENOMEM;
        return nullptr;
    }
    err = strncpy_s(pathChars.get(), path.length() + 1, path.c_str(), path.length());
    if (err != EOK) {
        return nullptr;
    }
    return pathChars;
}
} // namespace OHOS::FileManagement
#endif // FILEMGMT_COMMON_PATH_UTILS_H
