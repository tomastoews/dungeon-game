#include "MainMenu.h"

MainMenu::MainMenu() {

}

MainMenu::~MainMenu() {

}

void MainMenu::init(GameContext& ctx) {
    const size_t windowWidth = Config::WINDOW_WIDTH;
    const size_t windowHeight = Config::WINDOW_HEIGHT;
    int logoTextHeight = 120;

    // Logo Text

    logoText1 = std::make_unique<Text>(
        ctx, 
        "Dungeon", 
        SDL_Color{255,255,255,255}, 
        0,
        0,
        logoTextHeight,
        ctx.resourceManager.getFontPath("LogoFont")
    );
    logoText2 = std::make_unique<Text>(
        ctx, 
        "Game", 
        SDL_Color{255,255,255,255}, 
        0,
        0,
        logoTextHeight,
        ctx.resourceManager.getFontPath("LogoFont")
    );

    SDL_Rect logoText1Rect = logoText1->getRect();
    SDL_Rect logoText2Rect = logoText2->getRect();

    int logoYrefPos = (windowHeight/2) - (logoTextHeight/2);

    logoText1->setPosition(
        (windowWidth*0.75) - (logoText1Rect.w/2),
        logoYrefPos - (logoTextHeight/2)
    );
    logoText2->setPosition(
        (windowWidth*0.75) - (logoText2Rect.w/2),
        logoYrefPos + (logoTextHeight/3)
    );

    // Menu Entries

    std::vector<MenuEntryBaseData> baseEntries = {
        {
            "Resume",
            EntryState::Disabled,
            [&ctx](MenuEntry& self) {
                ctx.setDisplay(DisplayState::WORLD);
            }
        },
        {
            "Select a Level",
            EntryState::Enabled,
            [&ctx](MenuEntry& self) {
                ctx.setDisplay(DisplayState::LEVEL_SELECTOR);
            }
        },
        {
            "Help",
            EntryState::Enabled,
            [&ctx](MenuEntry& self) {
                ctx.setDisplay(DisplayState::HELP);
            }
        },
        {
            "Exit",
            EntryState::Enabled,
            [&ctx](MenuEntry& self) {
                ctx.exitGame();
            }
        }
    };
    
    int entryWidth = 300;
    int entryHeight = 50;
    int entryTextHeight = 30;
    int entryYGap = 10;
    int padding = 25;
    int margin = 25;
    int entryStartX = (windowWidth*0.25) - (entryWidth/2);
    int entryStartY = (windowHeight/2) - (((entryHeight+entryYGap)*baseEntries.size())/2);

    for (int i = 0; i < baseEntries.size(); i++) {
        MenuEntryBaseData& baseData = baseEntries.at(i);
        SDL_Rect boxRect = SDL_Rect{
            .x = entryStartX,
            .y = entryStartY + ((entryHeight + entryYGap) * i),
            .w = entryWidth,
            .h = entryHeight
        };
        SDL_Color backgroundColor = (
            selectedIndex == i && baseData.state == EntryState::Enabled
        ) ? white : black;
        SDL_Color textColor = (selectedIndex == i) ? black : white;
        if (baseData.state != EntryState::Enabled) textColor = gray;
        std::string fontPath = ctx.resourceManager.getFontPath("PrimaryFont");
        utils::size textSize = utils::getTextSize(baseData.text, fontPath, entryTextHeight);
        int textX = (boxRect.x + (boxRect.w/2)) - (textSize.width/2);
        int textY = (boxRect.y + (boxRect.h/2)) - (textSize.height/2);
        std::unique_ptr<Text> textElement = std::make_unique<Text>(
            ctx, 
            baseData.text, 
            textColor, 
            textX,
            textY,
            entryTextHeight,
            fontPath
        );
        menuEntries.emplace_back(MenuEntry(
            baseData.state,
            boxRect,
            backgroundColor,
            std::move(textElement),
            std::move(baseData.onClick)
        ));
    }

    // Set selectedIndex to the first enabled menu entry
    for (int i = 0; i < menuEntries.size(); i++) {
        MenuEntry& entry = menuEntries.at(i);
        if (entry.state == EntryState::Enabled) {
            selectMenuEntry(i);
            break;
        }
    }
}

void MainMenu::enableResumeEntry(bool value) {
    for (MenuEntry& entry : menuEntries) {
        if (entry.text->getText() == "Resume") {
            entry.state = EntryState::Enabled;
            entry.text->setColor(white);
            break;
        }
    }
}

void MainMenu::selectMenuEntry(int newIndex) {
    selectedIndex = newIndex;
    for (int i = 0; i < menuEntries.size(); i++) {
        MenuEntry& menuEntry = menuEntries.at(i);
        if (menuEntry.state != EntryState::Enabled) {
            continue;
        }
        if (selectedIndex == i) {
            menuEntry.backgroundColor = white;
            menuEntry.text->setColor(black);
        } else {
            menuEntry.backgroundColor = black;
            menuEntry.text->setColor(white);
        }
    }
}

void MainMenu::handleEvents(GameContext& ctx, SDL_Event &event) {
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_UP || event.key.keysym.sym == SDLK_LEFT) {
            if (selectedIndex > 0) {
                int i = selectedIndex - 1;
                while (i >= 0) {
                    MenuEntry& previousEntry = menuEntries.at(i);
                    if (previousEntry.state == EntryState::Enabled) {
                        selectMenuEntry(i);
                        break;
                    }
                    i--;
                }
            };
        }
        else if (event.key.keysym.sym == SDLK_DOWN || event.key.keysym.sym == SDLK_RIGHT) {
            size_t size = menuEntries.size();
            if (selectedIndex < size) {
                int i = selectedIndex + 1;
                while (i < size) {
                    MenuEntry& previousEntry = menuEntries.at(i);
                    if (previousEntry.state == EntryState::Enabled) {
                        selectMenuEntry(i);
                        break;
                    }
                    i++;
                }
            }
        }
        else if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_KP_ENTER) {
            MenuEntry& entry = menuEntries.at(selectedIndex);
            entry.onClick(entry);
        }
        else if (event.key.keysym.sym == SDLK_ESCAPE) {
            if (ctx.isLevelLoaded) {
                ctx.setDisplay(DisplayState::WORLD);
            }
        }
    }

    auto isWithinEntry = [](MenuEntry& entry, int mouseX, int mouseY) -> bool {
        return (
            mouseX > entry.boxRect.x && 
            mouseY > entry.boxRect.y &&
            mouseX < (entry.boxRect.x+entry.boxRect.w) &&
            mouseY < (entry.boxRect.y+entry.boxRect.h)
        );
    };

    // if (event.type == SDL_MOUSEMOTION) {
    //     // TODO: Run this if the mouse is within the menu entries container.
    //     for (int i = 0; i < menuEntries.size(); i++) {
    //         MenuEntry& entry = menuEntries.at(i);
    //         if (isWithinEntry(entry, event.motion.x, event.motion.y)) {
    //             selectMenuEntry(i);
    //             break;
    //         }
    //     }
    // }

    // if (event.type == SDL_MOUSEBUTTONDOWN) {
    //     // TODO: Run this if the mouse is within the menu entries container.
    //     if (event.button.button == 1) {
    //         for (int i = 0; i < menuEntries.size(); i++) {
    //             MenuEntry& entry = menuEntries.at(i);
    //             if (isWithinEntry(entry, event.button.x, event.motion.y)) {
    //                 menuEntries.at(selectedIndex).onClick(entry);
    //                 break;
    //             }
    //         }
    //     }
    // }
}

void MainMenu::update() {

}

void MainMenu::render(GameContext &ctx) {
    logoText1->render();
    logoText2->render();
    for (MenuEntry& menuEntry : menuEntries) {
        ctx.renderer.drawFilledRectangle(&menuEntry.boxRect, menuEntry.backgroundColor);
        menuEntry.text->render();
    }
}
