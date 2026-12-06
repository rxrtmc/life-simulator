#include <raylib.h>
#include <cstdlib>
#include <ctime>
#include "simulator.h"
#include "ui.h"

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SimulatorUI::DEFAULT_SCREEN_WIDTH, SimulatorUI::DEFAULT_SCREEN_HEIGHT,
               "Student Survival: 30-Day College Life Simulation");
    SetWindowMinSize(SimulatorUI::MIN_SCREEN_WIDTH, SimulatorUI::MIN_SCREEN_HEIGHT);
    SetTargetFPS(60);

    LifeSimulator game;
    SimulatorUI ui;
    ui.LoadResources();

    while (!WindowShouldClose()) {
        ui.Update(game);

        BeginDrawing();
            ui.Draw(game);
        EndDrawing();
    }

    ui.UnloadResources();
    CloseWindow();
    return 0;
}
