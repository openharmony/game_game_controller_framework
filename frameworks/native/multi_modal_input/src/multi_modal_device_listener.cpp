/*
 *  Copyright (c) 2025 Huawei Device Co., Ltd.
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#include <input_manager.h>
#include "multi_modal_device_listener.h"
#include "input_device_listener.h"
#include "gamecontroller_log.h"

namespace OHOS {
namespace GameController {
using namespace OHOS::MMI;
namespace {
const char* DEVICE_LISTENER_TYPE = "change";
}

MultiModalDeviceListener::MultiModalDeviceListener()
{
    inputDeviceListener_ = std::make_shared<InputDeviceListener>();
}

MultiModalDeviceListener::~MultiModalDeviceListener()
{
    inputDeviceListener_ = nullptr;
}

bool MultiModalDeviceListener::RegisterDevListenerByUser()
{
    std::lock_guard<std::mutex> lock(registerMutex_);
    isRegisterByUser_ = true;
    return RegisterDevListener();
}

void MultiModalDeviceListener::RegisterDevListenerBySystem()
{
    std::lock_guard<std::mutex> lock(registerMutex_);
    isRegisterBySystem_ = true;
    RegisterDevListener();
}

bool MultiModalDeviceListener::RegisterDevListener()
{
    if (registerDeviceResult_) {
        return true;
    }

    int32_t result = InputManager::GetInstance()->RegisterDevListener(DEVICE_LISTENER_TYPE,
                                                                      inputDeviceListener_);
    HILOGI("[MultiModalInput]RegisterDevListener is %{public}d", result);
    if (result != 0) {
        return false;
    }
    registerDeviceResult_ = true;
    return true;
}

void MultiModalDeviceListener::UnregisterDevListenerByUser()
{
    std::lock_guard<std::mutex> lock(registerMutex_);
    isRegisterByUser_ = false;
    UnregisterDevListener();
}

void MultiModalDeviceListener::UnregisterDevListenerBySystem()
{
    std::lock_guard<std::mutex> lock(registerMutex_);
    isRegisterBySystem_ = false;
    UnregisterDevListener();
}

void MultiModalDeviceListener::UnregisterDevListener()
{
    if (!registerDeviceResult_) {
        return;
    }

    if (isRegisterBySystem_ || isRegisterByUser_) {
        return;
    }

    // Unregister device listener only when both the system and the user are deregistered.
    int32_t result = InputManager::GetInstance()->UnregisterDevListener(DEVICE_LISTENER_TYPE,
                                                                        inputDeviceListener_);
    HILOGI("[MultiModalInput]UnregisterDevListener Result is %{public}d", result);
    registerDeviceResult_ = false;
}
}
}
