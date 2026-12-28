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

#ifndef GAME_CONTROLLER_MULTI_MODAL_DEVICE_LISTENER_H
#define GAME_CONTROLLER_MULTI_MODAL_DEVICE_LISTENER_H

#include <singleton.h>
#include <i_input_device_listener.h>
#include "gamecontroller_constants.h"

namespace OHOS {
namespace GameController {
using namespace OHOS::MMI;

/**
 * Listens for device online/offline events from the multi-mode input SA.
 */
class MultiModalDeviceListener : public DelayedSingleton<MultiModalDeviceListener> {
DECLARE_DELAYED_SINGLETON(MultiModalDeviceListener)

public:
    /**
     * Register the device online/offline listener with the multi-mode input SA by user.
     * @return true: success
     */
    bool RegisterDevListenerByUser();

    /**
     * Register the device online/offline listener with the multi-mode input SA by system.
     */
    void RegisterDevListenerBySystem();

    /**
     * Unregister the device online/offline listener by user.
     */
    void UnregisterDevListenerByUser();

    /**
     * Unregister the device online/offline listener by system.
     */
    void UnregisterDevListenerBySystem();

private:
    bool RegisterDevListener();

    void UnregisterDevListener();

private:
    std::mutex registerMutex_;

    /**
     * Device online/offline callback of the multi-mode input SA
     */
    std::shared_ptr<IInputDeviceListener> inputDeviceListener_;

    /**
     * Indicates whether the listener is registered by user
     */
    bool isRegisterByUser_{false};

    /**
     * Indicates whether the listener is registered by system
     */
    bool isRegisterBySystem_{false};

    /**
     * Indicates whether the device listener is registered with the multi-mode input SA
     */
    bool registerDeviceResult_{false};
};
}
}

#endif //GAME_CONTROLLER_MULTI_MODAL_DEVICE_LISTENER_H
