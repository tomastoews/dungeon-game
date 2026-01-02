#pragma once

#include <functional>
#include <stack>
#include "../ui/Text.h"

struct Button {
    SDL_Rect frameRect;
    Text text;
    std::function<void()> callback;
};

class Dialog {
public:
    Dialog();
    ~Dialog();
    void addButton(GameContext& ctx, std::string text, std::function<void()> callback);
private:
    std::string message;
    std::vector<Button> buttons;
};

class DialogManager {
public:
    void handleEvents(GameContext& ctx);
    void update(GameContext& ctx);
    void render(GameContext& ctx);
private:
    std::stack<Dialog*> dialogStack;
};
