#include <Geode/Geode.hpp>
#include <Geode/modify/DialogLayer.hpp>
#include <Geode/modify/GJShopLayer.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <Geode/modify/SecretLayer3.hpp>

using namespace geode::prelude;

// ---------------------------------------------------------------------------
// Dialogue lines
// ---------------------------------------------------------------------------

// GD's own portrait numbers (dialogIcon_###.png).
namespace icon {
    constexpr int shopkeeper = 5, shopkeeperMad = 31, shopkeeperSad = 32;
    constexpr int scratch = 8, scratchMad = 12, scratchShock = 13;
    constexpr int potbor = 19, potborShock = 21, potborMad = 23, potborSad = 24;
    constexpr int diamond = 40, diamondMad = 42;
}

struct Line {
    std::string name;
    std::string text;
    int icon = icon::scratch;  // GD portrait to use
    std::string face;          // Pseudo face ("happy", "smug"...). Replaces the GD portrait.
    float scale = 1.f;         // smaller text reads like a whisper
    bool blush = false;        // tints the portrait pink
};

Line say(std::string name, int portrait, std::string text) {
    return Line{std::move(name), std::move(text), portrait};
}
Line pseudo(std::string face, std::string text) {
    return Line{"Pseudo", std::move(text), icon::scratch, std::move(face)};
}
Line shopkeeper(std::string text, int p = icon::shopkeeper) { return say("Shopkeeper", p, std::move(text)); }
Line scratch(std::string text, int p = icon::scratch) { return say("Scratch", p, std::move(text)); }
Line potbor(std::string text, int p = icon::potbor) { return say("Potbor", p, std::move(text)); }
Line diamond(std::string text, int p = icon::diamond) { return say("Diamond Shopkeeper", p, std::move(text)); }

// Scene 1: the icon kit shop, the termite house.
std::vector<Line> sceneTermites() {
    return {
        shopkeeper("Ah, a customer. Welcome. I've been stuck in this shop since <cy>2013</c>."),
        shopkeeper("And now there are <cr><s150>termites</s></c>. In the walls. In the counter. In my <cr>hat</c>.", icon::shopkeeperSad),
        pseudo("happy", "Shopkeeper! My favourite customer! How's the house? Still standing?"),
        shopkeeper("<cr><s200>The termites ate my counter.</s></c>", icon::shopkeeperMad),
        pseudo("smug", "Ah. Those are <cy>premium termites</c>. Very rare. You're welcome."),
        shopkeeper("You <cr>sold</c> me this place, Pseudo!", icon::shopkeeperMad),
        pseudo("smug", "Psst. Help me find him a new place before he asks for a <cr>refund</c>."),
    };
}

// Scene 2: back at the icon kit shop after seeing the treasure room.
std::vector<Line> sceneFoundPlace() {
    return {
        shopkeeper("You're back! I think I found the perfect place."),
        shopkeeper("The <cy>treasure room</c>! There are other shopkeepers there. Actual <cg>neighbours</c>!"),
        pseudo("smug", "Great choice. I'll only charge you a small <cy>moving fee</c>. Of <cr>everything you own</c>."),
        shopkeeper("I should get packing."),
    };
}

// Scene 3: the treasure room, moving day, and the champ incident.
std::vector<Line> sceneChamp() {
    return {
        shopkeeper("<cr><s200>The damn termites got in my bag.</s></c>", icon::shopkeeperMad),
        pseudo("smug", "Moving fee's extra. <cy>Termite relocation</c> is premium."),
        scratch("What's all that <cr>ruckus</c>?", icon::scratchMad),
        shopkeeper("Sorry, champ. Just drilling in some boards."),
        scratch("Don't call me <cy>champ</c>.", icon::scratchMad),
        potbor("Yeah, don't call him <cy>champ</c>.", icon::potborMad),
        shopkeeper("Anyway, I'll be done soon. Okay, champ?"),
        scratch("<d040>.<d040>.<d040>. You called me <cy>champ</c>.", icon::scratchShock),
    };
}

// Scene 4: Potbor's shop, the necklace with no price tag.
std::vector<Line> sceneNecklace() {
    return {
        potbor("Hey! That's <cr>not for sale</c>.", icon::potborShock),
        potbor("You weren't supposed to see that.", icon::potborMad),
        pseudo("smug", "Ooh. <cl>Shiny</c>. For someone special, maybe? Someone who hates being called <cy>champ</c>?"),
        potbor("<s150>Get out of my shop.</s>", icon::potborMad),
    };
}

// Scene 5: Scratch's shop, he's had enough.
std::vector<Line> sceneScratchLeaves() {
    return {
        scratch("I've had enough. The drilling. The termites. The <cy>champ</c>.", icon::scratchMad),
        scratch("I'm moving in with the <cl>diamond shopkeeper</c>. I always liked that guy."),
        potbor("Wait, <cr>what</c>?", icon::potborShock),
    };
}

// Scene 6: the diamond shop, the rule book.
std::vector<Line> sceneRuleBook() {
    Line whisper = scratch(".<d030>.<d030>.<d030>okay. i like this guy.");
    whisper.scale = 0.6f;
    return {
        scratch("Wait, how'd you get in here?", icon::scratchShock),
        scratch("Ah, I remember. You can just<d060>.<d060>.<d060>.<d100> do that."),
        scratch("Anyways, please leave. I'm trying to focus. He's reading me the <cy>rules</c>."),
        diamond("Rule <cy>104</c>. No touching the <cl>shiny</c>."),
        diamond("Rule <cy>105</c>. No looking at the <cl>shiny</c> for too long."),
        diamond("Rule <cy>106</c>. Lights out at 9. The diamonds need their rest."),
        diamond("Rule <cy>107</c>. No calling anyone <cr>champ</c>."),
        whisper,
    };
}

// Scene 7: the basement, Potbor asks for love advice.
std::vector<Line> sceneLoveAdvice() {
    return {
        potbor("He moved in with the diamond guy. I had a <cl>necklace</c> and everything.", icon::potborSad),
        pseudo("smug", "Lucky for you, I sell <cg>love advice</c>. Only <cy>500 stars</c>."),
        potbor("<d040>.<d040>.<d040>.fine.", icon::potborSad),
        pseudo("happy", "Leave the necklace at the diamond shop. Sign the note <cp>secret admirer</c>. Foolproof."),
    };
}

// Scene 8: the diamond shop, the big moment.
std::vector<Line> sceneConfession() {
    Line blush = potbor("<cp>*blush*</c>");
    blush.blush = true;
    return {
        diamond("Diamond. For <cy>me</c>. <cl>Shiny</c>. Someone <cp>loves</c> me."),
        potbor("Psst! Keep him busy. I'll grab it."),
        diamond("Rule <cy>108</c>. Diamonds must be polished twice a day."),
        diamond("Rule <cy>109</c>. No sneezing near the <cl>shiny</c>."),
        diamond("Rule <cy>110</c>. All visitors must compliment the <cl>shiny</c>."),
        diamond("Rule <cy>111</c>. Absolutely no <cr>sneaking</c>."),
        scratch("Potbor? Is that for me?", icon::scratchShock),
        potbor("Uh<d080>.<d080>.<d080>.<d150> you know, I've always been wanting to tell you this.", icon::potborShock),
        scratch("What's up, <cy>champ</c>?"),
        diamond("I was almost at rule <cy>200</c> in the book. I was so close. <cr>You interrupted me.</c>", icon::diamondMad),
        potbor("I wanted to give this to you. You know, we've always been friends since update <cy>2.1</c>. And I want to be more than just friends."),
        potbor("Yeah, I think you were perfect."),
        scratch("Okay."),
        blush,
    };
}

// Scene 9: the basement, Pseudo takes the credit.
std::vector<Line> sceneCredit() {
    return {
        pseudo("smug", "<cg>Love advice</c>. <cy>500 stars</c>. Worked perfectly. You're welcome."),
    };
}

// What Pseudo says the first time you meet him.
std::vector<Line> pseudoIntro(bool monsterLocked) {
    if (!monsterLocked) {
        return {
            pseudo("sleepy", "Huh? Who let you in the <cy>basement</c>?"),
            pseudo("angry", "He left. Didn't even say goodbye. I'm keeping his <cy>roof</c> though."),
        };
    }
    return {
        pseudo("sleepy", "Huh? Who let you in the <cy>basement</c>?"),
        pseudo("shocked", "Wait<d030>.<d030>.<d030>. you can <cg>see</c> me?"),
        pseudo("smug", "I am <cy>King Pseudo</c>. This cage is my <cb>throne</c>. Don't ask what's inside."),
        pseudo("happy", "Don't worry about him. I named him <cl>Gerald</c>."),
        pseudo("happy", "I sell <cg>premium goods</c>. <cr>Legally questionable</c>, but very shiny."),
    };
}

// Random things Pseudo says after that.
Line pseudoChatter(bool monsterLocked) {
    std::vector<Line> lines = {
        pseudo("sleepy", "Shop's closed. The king is <cy>napping</c>."),
        pseudo("smug", "Want a <cy>crown</c>? It's cardboard. <cr>Still 500 stars.</c>"),
        pseudo("angry", "No refunds. <cr><s100>No refunds!</s></c>"),
        pseudo("smug", "I also sell <cl>termite insurance</c>. Ask the Shopkeeper how that went."),
    };
    if (monsterLocked) lines.push_back(pseudo("happy", "<cl>Gerald</c> says hi. <d040>Probably."));
    else lines.push_back(pseudo("angry", "Gerald never calls. Never writes."));
    return lines[rand() % lines.size()];
}

// ---------------------------------------------------------------------------
// Story progress
// ---------------------------------------------------------------------------

namespace stage {
    constexpr int start = 0, seeTreasureRoom = 1, backToShopkeeper = 2, movingDay = 3,
                  necklace = 4, scratchLeaves = 5, ruleBook = 6, loveAdvice = 7,
                  confession = 8, credit = 9, done = 10;
}

int getStage() {
    return (int)Mod::get()->getSavedValue<int64_t>("stage", 0);
}

void setStage(int s) {
    Mod::get()->setSavedValue<int64_t>("stage", s);
}

void checkRestart() {
    if (Mod::get()->getSettingValue<bool>("restart-story")) {
        setStage(stage::start);
        Mod::get()->setSavedValue<int64_t>("pseudo-met", 0);
        Mod::get()->setSettingValue<bool>("restart-story", false);
    }
}

void hint(std::string const& text) {
    if (Mod::get()->getSettingValue<bool>("show-hints"))
        Notification::create(text, NotificationIcon::Info, 4.f)->show();
}

// ---------------------------------------------------------------------------
// Showing dialogue
// ---------------------------------------------------------------------------

// Lines waiting to be picked up by the next DialogLayer, so it knows which
// portraits to swap for Pseudo's faces.
std::vector<Line> g_pending;

class StoryDelegate : public CCNode, public DialogDelegate {
public:
    std::function<void()> m_onDone;
    void dialogClosed(DialogLayer*) override {
        if (m_onDone) m_onDone();
    }
};

void play(std::vector<Line> lines, std::function<void()> onDone = nullptr) {
    auto objects = CCArray::create();
    for (auto const& line : lines) {
        objects->addObject(DialogObject::create(line.name, line.text, line.icon, line.scale, false, {255, 255, 255}));
    }
    g_pending = std::move(lines);
    auto layer = DialogLayer::createWithObjects(objects, 2);
    if (onDone) {
        auto del = new StoryDelegate();
        del->autorelease();
        del->m_onDone = std::move(onDone);
        layer->addChild(del);
        layer->m_delegate = del;
    }
    layer->animateInRandomSide();
    layer->addToMainScene();
}

// Runs something after the scene has finished sliding in.
void later(CCNode* node, float delay, std::function<void()> fn) {
    node->runAction(CCSequence::create(CCDelayTime::create(delay), CallFuncExt::create(std::move(fn)), nullptr));
}

class $modify(StoryDialogLayer, DialogLayer) {
    struct Fields {
        std::vector<Line> lines;
        int index = -1;
        bool ours = false;
    };

    void displayDialogObject(DialogObject* obj) {
        DialogLayer::displayDialogObject(obj);
        auto f = m_fields.self();
        f->index++;
        if (f->index == 0 && !g_pending.empty()) {
            f->lines = std::move(g_pending);
            g_pending.clear();
            f->ours = true;
        }
        if (!f->ours || f->index >= (int)f->lines.size()) return;
        auto const& line = f->lines[f->index];

        m_mainLayer->removeChildByID("pseudo-face"_spr);
        if (!m_characterSprite) return;
        m_characterSprite->setVisible(true);
        m_characterSprite->setColor({255, 255, 255});

        if (!line.face.empty()) {
            auto face = CCSprite::createWithSpriteFrameName(fmt::format("{}/pseudo-{}.png", GEODE_MOD_ID, line.face).c_str());
            if (face) {
                float height = m_characterSprite->getScaledContentSize().height;
                face->setScale(height / face->getContentSize().height);
                face->setPosition(m_characterSprite->getPosition());
                face->setID("pseudo-face"_spr);
                m_mainLayer->addChild(face, m_characterSprite->getZOrder());
                m_characterSprite->setVisible(false);
            }
        }
        if (line.blush) m_characterSprite->setColor({255, 160, 190});
    }
};

// ---------------------------------------------------------------------------
// Shops
// ---------------------------------------------------------------------------

class $modify(StoryShopLayer, GJShopLayer) {
    bool init(ShopType type) {
        if (!GJShopLayer::init(type)) return false;
        checkRestart();
        int s = getStage();

        // Potbor's shop: a necklace with no price tag.
        if (type == ShopType::Community && s == stage::necklace) addNecklace();

        Ref<GJShopLayer> self = this;
        later(this, 0.9f, [self, type]() {
            int s = getStage();
            if (type == ShopType::Normal && s == stage::start) {
                play(sceneTermites(), [] {
                    setStage(stage::seeTreasureRoom);
                    hint("Go have a look at the treasure room, then come back to the Shopkeeper.");
                });
            } else if (type == ShopType::Normal && s == stage::backToShopkeeper) {
                play(sceneFoundPlace(), [] {
                    setStage(stage::movingDay);
                    hint("Go see the Shopkeeper's new place in the treasure room.");
                });
            } else if (type == ShopType::Secret && s == stage::scratchLeaves) {
                play(sceneScratchLeaves(), [] {
                    setStage(stage::ruleBook);
                    hint("Scratch went to the diamond shop.");
                });
            } else if (type == ShopType::Diamond && s == stage::ruleBook) {
                play(sceneRuleBook(), [] {
                    setStage(stage::loveAdvice);
                    hint("Something's going on in the basement under the Vault of Secrets.");
                });
            } else if (type == ShopType::Diamond && s == stage::confession) {
                play(sceneConfession(), [] {
                    setStage(stage::credit);
                    hint("Go tell Pseudo how it went.");
                });
            }
        });
        return true;
    }

    void addNecklace() {
        auto sprite = CCSprite::createWithSpriteFrameName("necklace.png"_spr);
        if (!sprite) return;
        sprite->setScale(0.6f);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(StoryShopLayer::onNecklace));
        button->setID("necklace-button"_spr);

        auto winSize = CCDirector::get()->getWinSize();
        CCPoint pos = {winSize.width * 0.5f, winSize.height * 0.3f};
        if (m_shopKeeper && m_shopKeeper->getParent()) {
            auto world = m_shopKeeper->getParent()->convertToWorldSpace(m_shopKeeper->getPosition());
            pos = this->convertToNodeSpace(world) + CCPoint{75.f, -35.f};
        }
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->setID("necklace-menu"_spr);
        button->setPosition(pos);
        menu->addChild(button);
        this->addChild(menu, 100);
    }

    void onNecklace(CCObject*) {
        this->removeChildByID("necklace-menu"_spr);
        Ref<GJShopLayer> self = this;
        play(sceneNecklace(), [self] {
            setStage(stage::scratchLeaves);
            hint("Potbor kicked you out. Go check on Scratch in his shop.");
            // Kicked out of the shop, once the dialog is gone.
            later(self, 0.1f, [self] { self->onBack(nullptr); });
        });
    }
};

// ---------------------------------------------------------------------------
// The treasure room
// ---------------------------------------------------------------------------

class $modify(StoryRewardsLayer, SecretRewardsLayer) {
    bool init(bool fromShop) {
        if (!SecretRewardsLayer::init(fromShop)) return false;
        checkRestart();
        later(this, 0.9f, [] {
            int s = getStage();
            if (s == stage::seeTreasureRoom) {
                setStage(stage::backToShopkeeper);
                hint("Nice spot. Go back and tell the Shopkeeper in the icon kit.");
            } else if (s == stage::movingDay) {
                play(sceneChamp(), [] {
                    setStage(stage::necklace);
                    hint("Go check on Potbor in his shop.");
                });
            }
        });
        return true;
    }
};

// ---------------------------------------------------------------------------
// The basement: Pseudo on top of the cage
// ---------------------------------------------------------------------------

class $modify(StoryBasement, SecretLayer3) {
    bool init() {
        if (!SecretLayer3::init()) return false;
        checkRestart();

        auto sprite = CCSprite::createWithSpriteFrameName("pseudo-happy.png"_spr);
        if (!sprite) return true;
        sprite->setScale(40.f / sprite->getContentSize().height);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(StoryBasement::onPseudo));
        button->setID("pseudo-button"_spr);

        // Sit him on top of the cage bars, or near the middle if they're gone.
        auto winSize = CCDirector::get()->getWinSize();
        CCPoint pos = {winSize.width * 0.5f, winSize.height * 0.72f};
        if (m_dungeonBars && m_dungeonBars->getParent()) {
            auto top = m_dungeonBars->getPosition() +
                       CCPoint{0.f, m_dungeonBars->getScaledContentSize().height * (1.f - m_dungeonBars->getAnchorPoint().y)};
            pos = this->convertToNodeSpace(m_dungeonBars->getParent()->convertToWorldSpace(top)) + CCPoint{0.f, 20.f};
        }

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->setID("pseudo-menu"_spr);
        button->setPosition(pos);
        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    bool monsterLocked() {
        return m_dungeonBars && m_dungeonBars->isVisible();
    }

    void onPseudo(CCObject*) {
        int s = getStage();
        if (s == stage::loveAdvice) {
            play(sceneLoveAdvice(), [] {
                setStage(stage::confession);
                hint("Take the necklace to the diamond shop.");
            });
        } else if (s == stage::credit) {
            play(sceneCredit(), [] {
                setStage(stage::done);
                hint("The end! Pseudo will be here, napping on his throne.");
            });
        } else if (!Mod::get()->getSavedValue<int64_t>("pseudo-met", 0)) {
            play(pseudoIntro(monsterLocked()), [] { Mod::get()->setSavedValue<int64_t>("pseudo-met", 1); });
        } else {
            play({pseudoChatter(monsterLocked())});
        }
    }
};
