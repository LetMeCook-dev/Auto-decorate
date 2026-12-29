#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "decorator.hpp"

using namespace geode::prelude;

namespace {
    deco::Config readConfig() {
        auto mod = Mod::get();
        deco::Config cfg;
        auto mode = mod->getSettingValue<std::string>("mode");
        cfg.mode = mode == "Outline" ? deco::Mode::Outline
                 : mode == "Glow" ? deco::Mode::Glow : deco::Mode::Shadow;
        cfg.offsetX = static_cast<double>(mod->getSettingValue<int64_t>("offset-x"));
        cfg.offsetY = static_cast<double>(mod->getSettingValue<int64_t>("offset-y"));
        cfg.scale = mod->getSettingValue<double>("scale");
        cfg.color = static_cast<int>(mod->getSettingValue<int64_t>("color"));
        cfg.glowScale = mod->getSettingValue<double>("glow-scale");
        cfg.glowColor = static_cast<int>(mod->getSettingValue<int64_t>("glow-color"));
        cfg.editorLayer = static_cast<int>(mod->getSettingValue<int64_t>("editor-layer"));
        return cfg;
    }

    // Only decorate things that look like blocks, not triggers, orbs or deco
    bool isBlock(GameObject* object) {
        auto type = object->getType();
        return type == GameObjectType::Solid || type == GameObjectType::Slope;
    }
}

class $modify(DecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto sprite = ButtonSprite::create("Deco", "bigFont.fnt", "GJ_button_04.png", .7f);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(DecoEditorUI::onDeco));
        button->setID("deco-button"_spr);

        // Its own little menu, under the undo button at the top left
        auto menu = CCMenu::create();
        menu->setID("auto-deco-menu"_spr);
        menu->setContentSize({ 40.f, 40.f });
        menu->addChild(button);
        menu->setPosition({ 42.f, CCDirector::get()->getWinSize().height - 68.f });
        this->addChild(menu);
        return true;
    }

    void onDeco(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            Notification::create("Select some blocks first", NotificationIcon::Info, 2.f)->show();
            return;
        }

        std::vector<deco::Source> sources;
        for (auto object : CCArrayExt<GameObject*>(selected)) {
            if (!isBlock(object)) continue;
            deco::Source s;
            s.id = object->m_objectID;
            s.x = object->getPositionX();
            s.y = object->getPositionY();
            s.rotation = object->getRotation();
            s.flipX = object->m_isFlipX;
            s.flipY = object->m_isFlipY;
            sources.push_back(s);
        }

        if (sources.empty()) {
            Notification::create("No blocks in the selection to decorate", NotificationIcon::Info, 2.f)->show();
            return;
        }

        auto text = deco::build(sources, readConfig());
        auto created = m_editorLayer->createObjectsFromString(text, false, true);

        // Select the new decoration, so it's easy to move or delete
        if (created && created->count() > 0) {
            this->deselectAll();
            this->selectObjects(created, true);
            this->updateButtons();
        }
        Notification::create(
            fmt::format("Decorated {} block{}", sources.size(), sources.size() == 1 ? "" : "s"),
            NotificationIcon::Success, 2.f
        )->show();
    }
};
