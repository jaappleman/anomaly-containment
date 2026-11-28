#pragma once
#include <windows.h>
#include "Facility.h"
#include "OutputLog.h"

class GameInterface
{
private:
    const Facility& facility;
    const OutputLog& outputLog;

    HANDLE consoleHandle;

    void initializeConsole();
    void setCursorPosition(int x, int y);
    void clearScreen();

    static constexpr int SCREEN_WIDTH = 120;
    static constexpr int SCREEN_HEIGHT = 40;

    static constexpr int MENU_WIDTH = 30;
    static constexpr int DASHBOARD_HEIGHT = 22;

    static constexpr int MENU_X = 0;
    static constexpr int MENU_Y = 0;

    static constexpr int DASHBOARD_X = MENU_WIDTH;
    static constexpr int DASHBOARD_Y = 0;

    static constexpr int OUTPUT_X = MENU_WIDTH;
    static constexpr int OUTPUT_Y = DASHBOARD_HEIGHT;

    static constexpr int OUTPUT_HEIGHT =
        SCREEN_HEIGHT - DASHBOARD_HEIGHT;

    void drawPanelBorder(
        int x,
        int y,
        int width,
        int height,
        const std::string& title
    );

    void renderFacilityDashboard();
    void renderStaffSummary();
    void renderActiveProjects();
    void renderAnomalySummary();
    void renderOperationsLog();

public:
    GameInterface(
        const Facility& facility,
        const OutputLog& outputLog
    );

    void renderMainMenu();
    void render();
};