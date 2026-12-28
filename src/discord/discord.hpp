#pragma once

#include <discordpp.h>

namespace Shirag {
    class Discord {
    private:
        std::shared_ptr<discordpp::Client> client = std::make_shared<discordpp::Client>();
        discordpp::Activity activity{};
        bool isInit = false;

    public:
        void init(uint64_t AppID);
        void runCallbacks();
        void setActivityName(std::string nameText);
        void setActivityState(std::string stateText);
        void setActivityDetails(std::string detailsText);
        void updateActivity();
        bool isRunning() { return isInit; };

        /// Set to false to not send callbacks, activity still updates so enabling RPC again is seemless
        bool active = true;
    };
}