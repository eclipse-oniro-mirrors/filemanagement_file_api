/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef INTERFACES_KITS_JS_SRC_MOD_FS_PROPERTIES_COPY_LISTENER_ANI_PROGRESS_LISTENER_H
#define INTERFACES_KITS_JS_SRC_MOD_FS_PROPERTIES_COPY_LISTENER_ANI_PROGRESS_LISTENER_H

#include <memory>
#include <string>
#include <ani.h>
#include "i_progress_listener.h"

namespace OHOS::FileManagement::ModuleFileIO::ANI {

class ProgressListenerAni final : public IProgressListener {
public:
    ProgressListenerAni(ani_vm *vm, const ani_ref &listener)
        : handle_(std::make_shared<ListenerHandle>(vm, listener)) {}
    ~ProgressListenerAni() override = default;
    void InvokeListener(uint64_t progressSize, uint64_t totalSize) const override;

private:
    struct ListenerHandle {
        ani_vm *vm;
        ani_ref ref;
        ListenerHandle(ani_vm *vm, ani_ref ref) : vm(vm), ref(ref) {}
        ~ListenerHandle();
    };

    std::shared_ptr<ListenerHandle> handle_;
};

} // namespace OHOS::FileManagement::ModuleFileIO::ANI
#endif // INTERFACES_KITS_JS_SRC_MOD_FS_PROPERTIES_COPY_LISTENER_ANI_PROGRESS_LISTENER_H