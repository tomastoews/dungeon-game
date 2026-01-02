#include <print>
#include "../systems/LevelLoader.h"
#include "../core/DisplayState.h"
#include "../utils/utils.h"
#include "MainMenu.h"
#include "World.h"
#include "LevelSelector.h"

LevelSelector::LevelSelector() {

}

LevelSelector::~LevelSelector() {

}

void LevelSelector::init(GameContext& ctx) {
    const size_t windowWidth = Config::WINDOW_WIDTH;
    const size_t windowHeight = Config::WINDOW_HEIGHT;

    int containerWidth = (levelItemSize.width * levelCountX) + ( (levelCountX+1) * boxPadding );
    int containerHeight = (levelItemSize.height * levelCountY) + ( (levelCountY+1) * boxPadding );
    int containerX = (windowWidth/2)-(containerWidth/2);
    int containerY = (windowHeight/2)-(containerHeight/2);

    containerRect = { containerX, containerY, containerWidth, containerHeight };

    titleText = std::make_unique<Text>(
        ctx, 
        "Select a Level", 
        SDL_Color{255,255,255,255}, 
        50,
        50,
        40,
        ctx.resourceManager.getFontPath("PrimaryFont")
    );

    std::vector<std::string> levelFolders;
    std::filesystem::directory_iterator dirIter(std::filesystem::path("./levels"));

    for (const auto& entry : dirIter) {
        if (entry.is_directory()) {
            std::filesystem::path levelDir(entry.path());
            std::filesystem::directory_iterator levelIter(levelDir);
            bool tmxFilesFound = false;
            for (const auto& file : levelIter) {
                if (file.is_regular_file() && file.path().extension() == ".tmx") {
                    tmxFilesFound = true;
                    break;
                }
            }
            if (tmxFilesFound) {
                levelFolders.push_back(entry.path());
            }
        }
    }

    createLevelEntries(ctx, levelFolders);
}

void LevelSelector::createLevelEntries(GameContext& ctx, std::vector<std::string>& levelFolders) {
    int x = 0;
    int y = 0;

    for (int i = 0; i < levelFolders.size(); i++) {
        std::string levelFolder = levelFolders.at(i);
        int itemX = containerRect.x + ((x+1) * boxPadding) + (x * levelItemSize.width);
        int itemY = containerRect.y + ((y+1) * boxPadding) + (y * levelItemSize.height);
        SDL_Rect entryBox = { itemX, itemY, levelItemSize.width, levelItemSize.height };
        SDL_Color backgroundColor = (selectedIndex == i) ? white : black;
        SDL_Color borderColor = white;
        SDL_Color textColor = (selectedIndex == i) ? black : white;
     
        std::unique_ptr<Text> titleText = std::make_unique<Text>(
            ctx, 
            "Level " + std::to_string(i+1), 
            textColor, 
            entryBox.x + 10,
            entryBox.y + 10,
            30, 
            ctx.resourceManager.getFontPath("PrimaryFont")
        );

        SDL_Rect textRect = titleText->getRect();
        titleText->setPosition(
            (entryBox.x+(entryBox.w/2)) - (textRect.w/2),
            (entryBox.y+(entryBox.h/2)) - (textRect.h/2)
        );

        levels.emplace_back(LevelEntry(
            std::move(titleText),
            entryBox,
            backgroundColor,
            borderColor,
            levelFolder
        ));
        
        x++;
        if (x > levelCountX-1) {
            x = 0;
            y++;
        }
    }
}

void LevelSelector::selectLevelEntry(int newIndex) {
    selectedIndex = newIndex;
    for (int i = 0; i < levels.size(); i++) {
        LevelEntry& levelEntry = levels.at(i);
        if (selectedIndex == i) {
            levelEntry.backgroundColor = white;
            levelEntry.titleText->setColor(black);
        } else {
            levelEntry.backgroundColor = black;
            levelEntry.titleText->setColor(white);
        }
    }
}

void LevelSelector::handleEvents(GameContext& ctx, SDL_Event &event) {
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_LEFT) {
            if (selectedIndex > 0) selectLevelEntry(selectedIndex - 1);
        }
        else if (event.key.keysym.sym == SDLK_RIGHT) {
            if (selectedIndex < levels.size()-1) selectLevelEntry(selectedIndex + 1);
        }
        else if (event.key.keysym.sym == SDLK_UP) {
            if (selectedIndex > levelCountX-1) {
                selectLevelEntry(selectedIndex - levelCountX);
            }
        }
        else if (event.key.keysym.sym == SDLK_DOWN) {
            if (selectedIndex + levelCountX < levels.size()-1) {
                selectLevelEntry(selectedIndex + levelCountX);
            }
        }
        else if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_KP_ENTER) {
            LevelEntry& levelEntry = levels.at(selectedIndex);
            Level* level = LevelLoader::loadLevel(levelEntry.levelFolder, ctx);
            ctx.world.setLevel(ctx, level);
            ctx.mainMenu.enableResumeEntry(true);
            ctx.setDisplay(DisplayState::WORLD);
            ctx.isLevelLoaded = true;
        }
        else if (event.key.keysym.sym == SDLK_ESCAPE) {
            if (ctx.getPreviousDisplay() == DisplayState::WORLD) {
                ctx.setDisplay(DisplayState::WORLD);
            } else {
                ctx.setDisplay(DisplayState::MAIN_MENU);
            }
        }
    }
}

void LevelSelector::update() {

}

void LevelSelector::render(GameContext &ctx) {
    titleText->render();

    ctx.renderer.drawRectangle(&containerRect, white);

    for (LevelEntry& level : levels) {
        ctx.renderer.drawFilledRectangle(&level.boxRect, level.backgroundColor);
        ctx.renderer.drawRectangle(&level.boxRect, level.borderColor);
        level.titleText->render();
    }
}
