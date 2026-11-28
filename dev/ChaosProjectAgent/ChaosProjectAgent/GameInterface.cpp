#include <iostream>
#include <iomanip>
#include "GameInterface.h"

// Initialize the interface with references to existing game data.
GameInterface::GameInterface(
    const Facility& facility,
    const OutputLog& outputLog)
    : facility(facility),
    outputLog(outputLog),
    consoleHandle(GetStdHandle(STD_OUTPUT_HANDLE))
{
}

// Configure the console for the persistent game interface.
void GameInterface::initializeConsole()
{
    // Hide the blinking console cursor.
    CONSOLE_CURSOR_INFO cursorInfo;

    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;

    SetConsoleCursorInfo(consoleHandle, &cursorInfo);
}

// Move the console cursor to a specific screen position.
void GameInterface::setCursorPosition(int x, int y)
{
    COORD position;

    position.X = static_cast<SHORT>(x);
    position.Y = static_cast<SHORT>(y);

    SetConsoleCursorPosition(consoleHandle, position);
}

// Clear the console screen and return the cursor to the origin.
void GameInterface::clearScreen()
{
    CONSOLE_SCREEN_BUFFER_INFO screenInfo;

    if (!GetConsoleScreenBufferInfo(consoleHandle, &screenInfo))
    {
        return;
    }

    DWORD cellCount =
        screenInfo.dwSize.X * screenInfo.dwSize.Y;

    DWORD cellsWritten;
    COORD homePosition = { 0, 0 };

    FillConsoleOutputCharacter(
        consoleHandle,
        ' ',
        cellCount,
        homePosition,
        &cellsWritten
    );

    FillConsoleOutputAttribute(
        consoleHandle,
        screenInfo.wAttributes,
        cellCount,
        homePosition,
        &cellsWritten
    );

    SetConsoleCursorPosition(consoleHandle, homePosition);
}

// Draw a bordered panel with a title.
void GameInterface::drawPanelBorder(
    int x,
    int y,
    int width,
    int height,
    const std::string& title)
{
    // Top border.
    setCursorPosition(x, y);
    std::cout << "+" << std::string(width - 2, '-') << "+";

    // Side borders.
    for (int row = 1; row < height - 1; row++)
    {
        setCursorPosition(x, y + row);
        std::cout << "|";

        setCursorPosition(x + width - 1, y + row);
        std::cout << "|";
    }

    // Bottom border.
    setCursorPosition(x, y + height - 1);
    std::cout << "+" << std::string(width - 2, '-') << "+";

    // Panel title.
    if (!title.empty() && title.length() < static_cast<std::size_t>(width - 4))
    {
        setCursorPosition(x + 2, y);
        std::cout << " " << title << " ";
    }

    
}

// Display the main menu inside the left-side panel.
void GameInterface::renderMainMenu()
{
    int contentX = MENU_X + 2;
    int contentY = MENU_Y + 3;

    const std::string menuOptions[] =
    {
        "1. Facility Status",
        "2. Anomaly Registry",
        "3. Anomaly Dossiers",
        "4. Staff Roster",
        "5. Hire Staff",
        "6. Dismiss Staff",
        "7. Anomaly Maintenance",
        "8. Advance Day",
        "9. Facility Upgrades",
        "10. Start Campaign",
        "11. Exit"
    };

    for (int i = 0; i < 11; i++)
    {
        setCursorPosition(contentX, contentY + i);

        std::cout << menuOptions[i];
    }

    setCursorPosition(contentX, contentY + 13);
    std::cout << "Select an option:";
}

// Display facility resources and current operational status.
void GameInterface::renderFacilityDashboard()
{
    int contentX = DASHBOARD_X + 2;
    int contentY = DASHBOARD_Y + 2;

    setCursorPosition(contentX, contentY);
    std::cout << "Day: " << facility.getCurrentDay();

    setCursorPosition(contentX, contentY + 1);
    std::cout << "Power: " << facility.getPower();

    setCursorPosition(contentX, contentY + 2);
    std::cout << "Credits: " << facility.getCredits();

    setCursorPosition(contentX, contentY + 3);
    std::cout << "Facility Stability: "
        << facility.getFacilityStability() << "%";

    setCursorPosition(contentX, contentY + 4);
    std::cout << "Research Points: "
        << facility.getResearchPoints();
}

// Display staff roster statistics.
void GameInterface::renderStaffSummary()
{
    const auto& staffRoster = facility.getStaffRoster();

    int totalStaff = static_cast<int>(staffRoster.size());
    int availableStaff = 0;
    int assignedStaff = 0;

    for (const Staff* staff : staffRoster)
    {
        if (facility.isStaffAvailable(staff->getStaffId()))
        {
            availableStaff++;
        }
        else
        {
            assignedStaff++;
        }
    }

    int contentX = DASHBOARD_X + 35;
    int contentY = DASHBOARD_Y + 2;

    setCursorPosition(contentX, contentY);
    std::cout << "STAFF OVERVIEW";

    setCursorPosition(contentX, contentY + 1);
    std::cout << "Personnel: " << totalStaff;

    setCursorPosition(contentX, contentY + 2);
    std::cout << "Available: " << availableStaff;

    setCursorPosition(contentX, contentY + 3);
    std::cout << "Assigned: " << assignedStaff;
}

// Display currently active facility projects.
void GameInterface::renderActiveProjects()
{
    const auto& projects = facility.getActiveProjects();

    int contentX = DASHBOARD_X + 2;
    int contentY = DASHBOARD_Y + 8;

    setCursorPosition(contentX, contentY);
    std::cout << "ACTIVE FACILITY PROJECTS";

    if (projects.empty())
    {
        setCursorPosition(contentX, contentY + 1);
        std::cout << "No active projects.";
        return;
    }

    int row = 1;

    for (const FacilityProject* project : projects)
    {
        if (project == nullptr)
        {
            continue;
        }

        if (contentY + row >= DASHBOARD_Y + DASHBOARD_HEIGHT - 1)
        {
            break;
        }

        setCursorPosition(contentX, contentY + row);

        std::cout << project->getProjectName()
            << " | Days Remaining: "
            << project->getDaysRemaining();

        row++;
    }
}

// Display registered anomalies and their current stability.
void GameInterface::renderAnomalySummary()
{
    const auto& anomalies = facility.getAnomalies();

    int contentX = DASHBOARD_X + 52;
    int contentY = DASHBOARD_Y + 8;

    setCursorPosition(contentX, contentY);
    std::cout << "ANOMALY REGISTRY";

    if (anomalies.empty())
    {
        setCursorPosition(contentX, contentY + 1);
        std::cout << "No anomalies registered.";
        return;
    }

    int row = 1;

    for (const Anomaly& anomaly : anomalies)
    {
        if (contentY + row >= DASHBOARD_Y + DASHBOARD_HEIGHT - 1)
        {
            break;
        }

        std::string name = anomaly.getAnomalyName();

        if (name.length() > 22)
        {
            name = name.substr(0, 19) + "...";
        }

        setCursorPosition(contentX, contentY + row);

        std::cout << "AX"
            << std::setw(3)
            << std::setfill('0')
            << anomaly.getAnomalyId()
            << std::setfill(' ')
            << " " << name
            << " | " << anomaly.getStability() << "%";

        row++;
    }
}

// Display the most recent operational messages.
void GameInterface::renderOperationsLog()
{
    const auto& messages = outputLog.getMessages();

    int contentX = OUTPUT_X + 2;
    int contentY = OUTPUT_Y + 2;

    setCursorPosition(contentX, contentY);
    std::cout << "RECENT ACTIVITY";
    if (messages.empty())
    {
        setCursorPosition(contentX, contentY + 1);
        std::cout << "No recent activity.";
        return;
    }

    constexpr int MAX_VISIBLE_MESSAGES = OUTPUT_HEIGHT - 4;
    constexpr int MAX_MESSAGE_LENGTH = 84;

    int startIndex = 0;

    if (messages.size() > MAX_VISIBLE_MESSAGES)
    {
        startIndex = static_cast<int>(
            messages.size() - MAX_VISIBLE_MESSAGES
            );
    }

    int row = 1;

    for (int i = startIndex;
        i < static_cast<int>(messages.size());
        i++)
    {
        std::string message = messages[i];

        if (message.length() > MAX_MESSAGE_LENGTH)
        {
            message = message.substr(0, MAX_MESSAGE_LENGTH - 3) + "...";
        }

        setCursorPosition(contentX, contentY + row);
        std::cout << "> " << message;

        row++;
    }
}

// Initialize and draw the game interface layout.
void GameInterface::render()
{
    initializeConsole();
    clearScreen();

    drawPanelBorder(
        MENU_X,
        MENU_Y,
        MENU_WIDTH,
        SCREEN_HEIGHT,
        "MAIN MENU"
    );

    drawPanelBorder(
        DASHBOARD_X,
        DASHBOARD_Y,
        SCREEN_WIDTH - MENU_WIDTH,
        DASHBOARD_HEIGHT,
        "FACILITY DASHBOARD"
    );

    drawPanelBorder(
        OUTPUT_X,
        OUTPUT_Y,
        SCREEN_WIDTH - MENU_WIDTH,
        OUTPUT_HEIGHT,
        "OPERATIONS LOG"
    );

    renderFacilityDashboard();
    renderStaffSummary();
    renderActiveProjects();
    renderAnomalySummary();
    renderOperationsLog();
    renderMainMenu();
}