/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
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

#include <memory>
#include <securec.h>
#include <tuple>

#include "class_stat/stat_entity.h"
#include "class_stat/stat_n_exporter.h"
#include "common_func.h"
#include "file_utils.h"
#include "filemgmt_libhilog.h"
#include "file_fs_metrics.h"
#include "path_utils.h"

namespace OHOS::FileManagement::ModuleFileIO {
using namespace std;
using namespace OHOS::FileManagement::LibN;
const std::string SCHEME_FILE = "file";

static string ParsePath(const string &pathStr)
{
#if !defined(WIN_PLATFORM) && !defined(IOS_PLATFORM) && !defined(CROSS_PLATFORM) && !defined(PREVIEW_LINUX)
    if (pathStr.find("://") != string::npos) {
        Uri uri(pathStr);
        string uriType = uri.GetScheme();
        if (uriType == SCHEME_FILE) {
            AppFileService::ModuleFileUri::FileUri fileUri(pathStr);
            string realPath = fileUri.GetRealPath();
            return realPath;
        }
    }
#endif
    return pathStr;
}

static shared_ptr<FileInfo> CreateFileInfoFromPath(const string &path, int &err)
{
#if !defined(WIN_PLATFORM) && !defined(IOS_PLATFORM) && !defined(PREVIEW_LINUX)
    auto pathChars = CreatePathChars(path, err);
    if (pathChars == nullptr) {
        HILOGE("Failed to copy file path, ret: %{public}d", err);
        return nullptr;
    }
    auto fileInfo = CreateSharedPtr<FileInfo>(FileInfo { true, move(pathChars), {} });
    if (fileInfo == nullptr) {
        err = ENOMEM;
        HILOGE("Failed to request heap memory.");
        return nullptr;
    }
    return fileInfo;
#else
    err = 0;
    return make_shared<FileInfo>();
#endif
}

// Take the whole StatEntity so that arg->fileInfo_ is read only inside the
// platform guard: the member exists only where location resolution is compiled
// in (see stat_entity.h).
static NVal InstantiateStatVal(napi_env env, const shared_ptr<StatEntity> &arg, bool async)
{
#if !defined(WIN_PLATFORM) && !defined(IOS_PLATFORM) && !defined(PREVIEW_LINUX)
    return CommonFunc::InstantiateStat(env, arg->stat_, arg->fileInfo_, async);
#else
    return CommonFunc::InstantiateStat(env, arg->stat_, async);
#endif
}

// Create the FileInfo for stat location resolution, reporting the metric and
// throwing the JS error on failure, so that Sync/Async share the same guard.
static shared_ptr<FileInfo> CreateStatFileInfo(napi_env env, const string &path, const char *event)
{
    int err = ENOMEM;
    auto fileInfo = CreateFileInfoFromPath(path, err);
    if (fileInfo == nullptr) {
        METRICS_ERROR(event, NError(err).GetErrCode());
        NError(err).ThrowErr(env);
    }
    return fileInfo;
}

napi_value Lstat::Sync(napi_env env, napi_callback_info info)
{
    NFuncArg funcArg(env, info);
    if (!funcArg.InitArgs(NARG_CNT::ONE)) {
        HILOGE("Number of arguments unmatched");
        NError(EINVAL).ThrowErr(env);
        return nullptr;
    }
    auto [resGetFirstArg, pathPtr, ignore] = NVal(env, funcArg[NARG_POS::FIRST]).ToUTF8StringPath();
    if (!resGetFirstArg) {
        HILOGE("Invalid path");
        NError(EINVAL).ThrowErr(env);
        return nullptr;
    }
    string path = ParsePath(string(pathPtr.get()));
    std::unique_ptr<uv_fs_t, decltype(CommonFunc::fs_req_cleanup)*> lstat_req = {
        new (std::nothrow) uv_fs_t, CommonFunc::fs_req_cleanup };
    if (!lstat_req) {
        HILOGE("Failed to request heap memory.");
        METRICS_ERROR("CoreFileKit.fileio.Dyn.lstatSync.Err", NError(ENOMEM).GetErrCode());
        NError(ENOMEM).ThrowErr(env);
        return nullptr;
    }
    int ret = uv_fs_lstat(nullptr, lstat_req.get(), path.c_str(), nullptr);
    if (ret < 0) {
        HILOGE("Failed to get stat of file, ret: %{public}d", ret);
        METRICS_ERROR("CoreFileKit.fileio.Dyn.lstatSync.Err", NError(ret).GetErrCode());
        NError(ret).ThrowErr(env);
        return nullptr;
    }
#if !defined(WIN_PLATFORM) && !defined(IOS_PLATFORM) && !defined(PREVIEW_LINUX)
    auto fileInfo = CreateStatFileInfo(env, path, "CoreFileKit.fileio.Dyn.lstatSync.Err");
    if (fileInfo == nullptr) {
        return nullptr;
    }
    return CommonFunc::InstantiateStat(env, lstat_req->statbuf, fileInfo).val_;
#else
    return CommonFunc::InstantiateStat(env, lstat_req->statbuf).val_;
#endif
}

static NError LstatExec(shared_ptr<StatEntity> arg, const string &path, shared_ptr<FileInfo> fileInfo)
{
    std::unique_ptr<uv_fs_t, decltype(CommonFunc::fs_req_cleanup)*> lstat_req = {
        new (std::nothrow) uv_fs_t, CommonFunc::fs_req_cleanup };
    if (!lstat_req) {
        HILOGE("Failed to request heap memory.");
        return NError(ENOMEM);
    }
    int ret = uv_fs_lstat(nullptr, lstat_req.get(), path.c_str(), nullptr);
    if (ret < 0) {
        HILOGE("Failed to get stat of file, ret: %{public}d", ret);
        return NError(ret);
    }
    arg->stat_ = lstat_req->statbuf;
#if !defined(WIN_PLATFORM) && !defined(IOS_PLATFORM) && !defined(PREVIEW_LINUX)
    arg->fileInfo_ = fileInfo;
#endif
    return NError(ERRNO_NOERR);
}

napi_value Lstat::Async(napi_env env, napi_callback_info info)
{
    NFuncArg funcArg(env, info);
    if (!funcArg.InitArgs(NARG_CNT::ONE, NARG_CNT::TWO)) {
        HILOGE("Number of arguments unmatched");
        NError(EINVAL).ThrowErr(env);
        return nullptr;
    }
    auto [resGetFirstArg, tmp, unused] = NVal(env, funcArg[NARG_POS::FIRST]).ToUTF8StringPath();
    if (!resGetFirstArg) {
        HILOGE("Invalid path");
        NError(EINVAL).ThrowErr(env);
        return nullptr;
    }
    string path = ParsePath(string(tmp.get()));
    auto arg = CreateSharedPtr<StatEntity>();
    if (arg == nullptr) {
        HILOGE("Failed to request heap memory.");
        METRICS_ERROR("CoreFileKit.fileio.Dyn.lstat.Err", NError(ENOMEM).GetErrCode());
        NError(ENOMEM).ThrowErr(env);
        return nullptr;
    }
    auto fileInfo = CreateStatFileInfo(env, path, "CoreFileKit.fileio.Dyn.lstat.Err");
    if (fileInfo == nullptr) {
        return nullptr;
    }
    auto cbExec = [arg, path, fileInfo]() -> NError {
        auto err = LstatExec(arg, path, fileInfo);
        if (err) {
            METRICS_ERROR("CoreFileKit.fileio.Dyn.lstat.Err", err.GetErrCode());
        }
        return err;
    };
    auto cbCompl = [arg](napi_env env, NError err) -> NVal {
        if (err) {
            return { env, err.GetNapiErr(env) };
        }
        return InstantiateStatVal(env, arg, true);
    };
    NVal thisVar(env, funcArg.GetThisVar());
    if (funcArg.GetArgc() == NARG_CNT::ONE) {
        return NAsyncWorkPromise(env, thisVar).Schedule(PROCEDURE_LSTAT_NAME, cbExec, cbCompl).val_;
    }
    NVal cb(env, funcArg[NARG_POS::SECOND]);
    return NAsyncWorkCallback(env, thisVar, cb, PROCEDURE_LSTAT_NAME)
        .Schedule(PROCEDURE_LSTAT_NAME, cbExec, cbCompl).val_;
}
} // namespace OHOS::FileManagement::ModuleFileIO
