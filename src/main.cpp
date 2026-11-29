#include <Geode/Geode.hpp>

using namespace geode::prelude;
#include <Geode/modify/SupportLayer.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/RateStarsLayer.hpp>
#include <Geode/modify/RateStarsModLayer.hpp>
#include <Geode/modify/RateDemonLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

template<typename Base, typename T>
inline bool instanceof(const T* ptr) {
    return dynamic_cast<const Base*>(ptr) != nullptr;
}

class modCheck {
public:
    void DelayMod(CCObject* sender) {
        auto scene = CCDirector::get()->getRunningScene();

        for (auto pObj : CCArrayExt<CCObject*>(static_cast<CCScene*>(scene)->getChildren())) {
            if (instanceof<UploadActionPopup>(pObj)) {
                auto Check = static_cast<UploadActionPopup*>(pObj);

                bool oldNames = Mod::get()->getSettingValue<bool>("oldNames");
                if (Mod::get()->getSettingValue<int64_t>("modType") == 1) {
                    Check->showSuccessMessage(oldNames ? "Success! Moderator access granted." : "Success! Rating Advisor access granted.");
                }
                if (Mod::get()->getSettingValue<int64_t>("modType") == 2) {
                    Check->showSuccessMessage(oldNames ? "Success! Elder Moderator access granted." : "Success! Moderator access granted.");
                }
            }
        }
    }

    void DelayRate(CCObject* sender) {
        auto scene = CCDirector::get()->getRunningScene();

        for (auto pObj : CCArrayExt<CCObject*>(static_cast<CCScene*>(scene)->getChildren())) {
            if (instanceof<UploadActionPopup>(pObj)) {
                auto Check = static_cast<UploadActionPopup*>(pObj);
                Check->showSuccessMessage("Rating submitted!");
            }
        }
    }
};

class $modify(SupportLayer) {
    void onRequestAccess(CCObject* sender) {
        auto GM = GameManager::sharedState();

        if (Mod::get()->getSettingValue<int64_t>("modType") == 3) {
            SupportLayer::onRequestAccess(sender);
            GM->m_hasRP = 0;
        }
        else {
            auto popup = UploadActionPopup::create(nullptr, "Loading...");
            popup->show();
            popup->runAction(CCSequence::create(
                CCDelayTime::create(1),
                CCCallFunc::create(this, callfunc_selector(modCheck::DelayMod)),
                nullptr
            ));
            GM->m_hasRP = Mod::get()->getSettingValue<int64_t>("modType");
        }
    }	
};

class $modify(ProfilePage) {
    void loadPageFromUserInfo(GJUserScore* p0) {
        int type = Mod::get()->getSettingValue<int64_t>("modType");
        if (this->m_ownProfile) {
            switch(type) {
                case 1:
                case 2:
                case 3:
                    p0->m_modBadge = type;
                    break;
            }
        }
        ProfilePage::loadPageFromUserInfo(p0);
    }
};

class $modify(RateStarsLayer) {
    void onRate(CCObject* sender) {
        // In GD 2.2091 the Suggest Stars popup has a different child layout
        // than in 2.2081, so the old getChildrenCount() == 3 check failed
        // and the real server request ran instead, showing
        // "Failed. Please try again later." Always fake the rating instead,
        // the same way RateDemonLayer already does.
        auto popup = UploadActionPopup::create(nullptr, "Sending rating...");
        popup->show();
        popup->runAction(CCSequence::create(
            CCDelayTime::create(1),
            CCCallFunc::create(this, callfunc_selector(modCheck::DelayRate)),
            nullptr
        ));
    }
};

// GD 2.209 added RateStarsModLayer for the "Advisor: Suggest Stars"
/// moderator popup. It did not exist in 2.2081, so the original mod never
// hooked it — Submit sent a real request to RobTop's server, which failed
// with "Failed. Please try again later." Hook it the same way as the others.
class $modify(RateStarsModLayer) {
    void onRate(CCObject* sender) {
        auto popup = UploadActionPopup::create(nullptr, "Sending rating...");
        popup->show();
        popup->runAction(CCSequence::create(
            CCDelayTime::create(1),
            CCCallFunc::create(this, callfunc_selector(modCheck::DelayRate)),
            nullptr
        ));
    }
};

class $modify(RateDemonLayer) {
    void onRate(CCObject* sender) {
        auto popup = UploadActionPopup::create(nullptr, "Sending rating...");
        popup->show();
        popup->runAction(CCSequence::create(
            CCDelayTime::create(1),
            CCCallFunc::create(this, callfunc_selector(modCheck::DelayRate)),
            nullptr
        ));
    }
};

class $modify(LevelInfoLayer) {
    void levelDeleteFailed(int a1) {
        auto scene = CCDirector::get()->getRunningScene();

        if (Mod::get()->getSettingValue<int64_t>("modType") == 1 ||
            Mod::get()->getSettingValue<int64_t>("modType") == 2) {

            FLAlertLayer::create("Level Deleted", "The level has been removed from the server", "OK")->show();

            for (auto pObj : CCArrayExt<CCObject*>(this->getChildren())) {
                if (instanceof<LoadingCircle>(pObj)) {
                    auto loadingCircle = static_cast<LoadingCircle*>(pObj);
                    loadingCircle->setVisible(false);
                }
            }
        }
        else {
            LevelInfoLayer::levelDeleteFailed(a1);
        }
    }
};
