# 2D Dungeon Game + Underlying Game Engine

A 2D tile-based game written in C++ and SDL2

All subsystems communicate with each other by a game context.
The game class manages all screens, subsystems, their lifetimes and behaves like a global mediator.

Each level is a collection of maps. The maps are connected via special 
interactive tiles placed in front of every door that trigger teleportation to a different map. 

Current input device: keyboard only.

## TODOs:
- Implement a dialog/modal system (with callback functions)
- Improve and decouple the message/notification display in gameplay mode
- Complete InventoryModal/InventoryUI:
    - It is shown as an overlay (like the HUD)
    - It is only the UI (it doesn't manage the inventory)
    - It has access to the inventory data stored in the Inventory class (ctx.inventory)
    - It is implemented using the dialog/modal system
    - Collectables can be applied to the current tile the player is on
    - The world can add/change collected items (ctx.inventory.addCoin(coin))
- Add an audio system
    - Task queue
    - Asynchronously adding tasks
    - Asynchronously playing tasks
    - Multiple channels
- Music and sound effects:
    - Looped background music for the main menu
    - Sound effect -> player collects a coin/key
    - Sound effect -> player runs onto a closed door
    - Sound effect -> player opens a door (map teleportation) 
- Input system
    - Support for a keyboard
    - Support for a PlayStation 3 controller
    - Define input mappings to provide a simple and unified API to other systems
    - Example: KB.UP or PSC.UP or PSC.StickUp -> need to change one state variable
    - Either automatically detect the actively used input device and perform 
      mapping during gameplay or provide a switch option on a settings screen
    - Is accessible via GameContext (ctx.input)
- Map transition manager:
    1. Disable input system
    2. Screen fades from transparent to black
    3. The current map is swapped
    4. The player's position is set to the specified spawn point
    5. Screen fades from black to transparent
    6. Enable input system
- Move the interaction logic of each entity into their own onInteraction(ctx) method
- Add stack-based navigation for screens and dialogs
- Complete the map validation functionality
- Create lightweight graphical UI elements/components
- Add delta time to improve FPS rendering
- Move Text::render() functionality into Renderer -> ctx.renderer.drawText(const Text&) to keep rendering calls consistent
- Replace all raw pointers with std::unique_ptr
- After loading a level, reset the main menu's selected entry index to 0 so that 'Resume' is always selected by default
- When levels become larger and more complex -> Implement a game save system (like in Max Payne 2)
- Nice to have: move "tile ID to spritesheet index"-mapping from resource manager into text files to avoid recompilations
- Add namespaces for each folder/domain

## Build
- C++17
- SDL2, SDL2_image, SDL2_ttf
- Tested on Linux

## Screenshots
### Main Menu Screen
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/main-menu.png?raw=true)

### Level Selection Screen
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/level-selector.png?raw=true)

### Help Screen
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/help.png?raw=true)

### Level 1 loaded
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/level1.png?raw=true)

### Level 2 loaded 
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/level2.png?raw=true)

### Level 2 loaded (Debug mode enabled)
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/level2-debug-mode.png?raw=true)

### Level 2 loaded (Showing a message)
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/level2-message-box.png?raw=true)

### Level 2 loaded (Map 2 is active)
![Screenshot](https://raw.githubusercontent.com/tomastoews/dungeon-game/main/screenshots/level2-map2.png?raw=true)
