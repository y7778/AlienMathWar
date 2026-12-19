# ALIEN MATH WAR — Unreal Engine 5 starter

Third-person dark sci-fi math shooter prototype. The alien player must solve a mixed arithmetic question before each plasma shot.

## Included
- UE5 C++ project module and third-person character/camera
- WASD movement, mouse look, Space jump
- Left mouse starts a question; number keys enter the answer; Enter submits; Backspace clears
- Random addition, subtraction, multiplication and exact division
- Monster AI prototype that chases and attacks the player

## Build
Requires Unreal Engine 5.4 (or compatible UE5) and Visual Studio 2022 with Game Development with C++.
1. Right-click AlienMathWar.uproject and generate Visual Studio project files.
2. Build Development Editor / Win64.
3. Open the project, create a level with a PlayerStart and place monster Blueprint children in it.
4. Add skeletal meshes, animations, materials, environment, UI and sound assets in the editor.

## Controls
WASD move · Mouse look · Space jump · Left click start math challenge · Number keys answer · Enter submit · Backspace clear

This is source code, not a compiled game. The repository's GitHub Actions workflow can package the project only on a Windows runner that already has a licensed Unreal Engine installation and the required build tools. No Unreal assets are included.
