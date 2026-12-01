/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef SYS_INSTALLER_ACTION_PROCESSER_H
#define SYS_INSTALLER_ACTION_PROCESSER_H

#include <deque>
#include <map>
#include <mutex>
#include <atomic>
#include "iaction.h"
#include "macros_updater.h"
#include "status_manager.h"

namespace OHOS {
namespace SysInstaller {
class ActionProcesser {
public:
    ActionProcesser(std::shared_ptr<StatusManager> statusManager) : statusManager_(statusManager) {}
    ~ActionProcesser() = default;

    bool IsRunning();
    bool IsPending();
    void SetPending(bool pending);
    void AddAction(std::unique_ptr<IAction> action);
    void Start();
    bool Stop();
    bool SetUpdateMode(UpdateVabMode mode);

private:
    void CompletedAction(InstallerErrCode errCode, const std::string &errStr);
    void StartNextAction(InstallerErrCode errCode);

    std::recursive_mutex mutex_;
    std::shared_ptr<StatusManager> statusManager_ {};
    std::deque<std::unique_ptr<IAction>> actionQue_ {};
    std::unique_ptr<IAction> curAction_ {};
    std::atomic<bool> isRunning_ = false;
    std::atomic<bool> isPending_ = false;
    InstallerMode installMode_ {SYS_BACKGROUND_UPDATE_MODE};
};
} // SysInstaller
} // namespace OHOS
#endif // SYS_INSTALLER_ACTION_PROCESSER_H
