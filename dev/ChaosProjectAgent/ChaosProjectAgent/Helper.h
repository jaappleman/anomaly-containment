#pragma once

// ============================================================
// Helper.h
// Purpose: Provides shared utilities for console presentation,
//          input validation, randomization, and general
//          programming operations.
// ============================================================

// ======================== Includes ==========================

#include <conio.h>
#include <functional>
#include <string>
#include <Windows.h>

// ===================== Helper Namespace =====================

namespace Helper
{
	// ================= Console Display Colors ================

	// BLUE
	inline const std::string BLUE = "\033[34m";
	inline const std::string LIGHT_BLUE = "\033[94m";
	inline const std::string SKY_BLUE = "\033[38;5;117m";
	inline const std::string DEEP_BLUE = "\033[38;5;27m";
	inline const std::string ELECTRIC_BLUE = "\033[38;5;39m";
	inline const std::string STEEL_BLUE = "\033[38;5;67m";
	inline const std::string ICE_BLUE = "\033[38;5;159m";
	inline const std::string MIDNIGHT_BLUE = "\033[38;5;17m";
	inline const std::string CYAN = "\033[36m";
	// GREEN
	inline const std::string GREEN = "\033[32m";
	inline const std::string LIME = "\033[38;5;118m";
	inline const std::string MINT = "\033[38;5;121m";
	inline const std::string LIGHT_GREEN = "\033[92m";
	inline const std::string EMERALD = "\033[38;5;40m";
	inline const std::string FOREST_GREEN = "\033[38;5;22m";
	inline const std::string TEAL = "\033[38;5;43m";
	inline const std::string OLIVE = "\033[38;5;142m";
	inline const std::string NEON_GREEN = "\033[38;5;46m";
	// RED
	inline const std::string RED = "\033[31m";
	inline const std::string CRIMSON = "\033[38;5;160m";
	inline const std::string SCARLET = "\033[38;5;196m";
	inline const std::string DARK_RED = "\033[38;5;88m";
	inline const std::string BRICK_RED = "\033[38;5;124m";
	inline const std::string CORAL_RED = "\033[38;5;203m";
	inline const std::string SALMON = "\033[38;5;210m";
	// PURPLE & VIOLET
	inline const std::string PURPLE = "\033[35m";
	inline const std::string LAVENDER = "\033[38;5;183m";
	inline const std::string VIOLET = "\033[38;5;129m";
	inline const std::string INDIGO = "\033[38;5;54m";
	inline const std::string DEEP_PURPLE = "\033[38;5;91m";
	inline const std::string MAGENTA = PURPLE;
	inline const std::string NEON_PURPLE = "\033[38;5;165m";
	inline const std::string AMETHYST = "\033[38;5;141m";
	inline const std::string ORCHID = "\033[38;5;170m";
	// PINK
	inline const std::string PINK = "\033[95m";
	inline const std::string LIGHT_PINK = "\033[38;5;218m";
	inline const std::string HOT_PINK = "\033[38;5;205m";
	inline const std::string SOFT_PINK = "\033[38;5;213m";
	// YELLOW & GOLD
	inline const std::string YELLOW = "\033[33m";
	inline const std::string GOLD = "\033[38;5;220m";
	inline const std::string BRIGHT_YELLOW = "\033[93m";
	inline const std::string LEMON = "\033[38;5;226m";
	inline const std::string AMBER = "\033[38;5;214m";
	inline const std::string DARK_GOLD = "\033[38;5;136m";
	inline const std::string PALE_YELLOW = "\033[38;5;229m";
	inline const std::string CHAMPAGNE = "\033[38;5;223m";
	inline const std::string SUNFLOWER = GOLD;
	// ORANGE
	inline const std::string ORANGE = "\033[38;5;208m";
	inline const std::string DARK_ORANGE = "\033[38;5;166m";
	inline const std::string BRIGHT_ORANGE = "\033[38;5;202m";
	inline const std::string PEACH = "\033[38;5;216m";
	inline const std::string APRICOT = "\033[38;5;215m";
	inline const std::string TANGERINE = ORANGE;
	// WHITE & GRAY & BLACK
	inline const std::string WHITE = "\033[37m";
	inline const std::string BRIGHT_WHITE = "\033[97m";
	inline const std::string SILVER = "\033[38;5;250m";
	inline const std::string LIGHT_GRAY = "\033[38;5;245m";
	inline const std::string GRAY = "\033[38;5;244m";
	inline const std::string DARK_GRAY = "\033[38;5;240m";
	inline const std::string CHARCOAL = "\033[38;5;236m";
	inline const std::string BLACK = "\033[38;5;16m";
	// EFFECTS
	inline const std::string RESET = "\033[0m";
	inline const std::string BOLD = "\033[1m";
	inline const std::string DIM = "\033[2m";
	inline const std::string ITALIC = "\033[3m";
	inline const std::string UNDERLINE = "\033[4m";
	inline const std::string BLINK = "\033[5m";
	inline const std::string REVERSE = "\033[7m";
	inline const std::string HIDDEN = "\033[8m";
	inline const std::string STRIKETHROUGH = "\033[9m";


	// ================= Console Display =========================
	
	// Display the campaign banner
	void campaignBanner();

	// Display the shut down banner
	void shutdownBanner();

	// Display the blank C.H.A.O.S. organization emblem.
	void ChaosBlank();

	// Display the C.H.A.O.S. organization emblem.
	void ChaosFoundation();

	// Display the C.H.A.O.S. continuity protocol icon
	void ChaosPersistence();

	// Display the secret console splash screen
	void RestrictedTerminalSplash();

	// Display the anomaly containment menu emblem.
	void AnomalyMenuIcon();

	// Display the random event alert icon
	void EmergencyBroadcastIcon();

	// Display the anomaly containment title artwork.
	void AnomalyTitle();

	// Display the anomaly containment banner artwork.
	void AnomalyBanner();

	// Display the Asphodel unlock artwork.
	void AsphodelUnlock();

	// Display the dev manual save option artwork.
	void CakeIsALie();

	// ================= Secret Console Access ====================

	// Check for the secret console activation phrase.
	bool IsSecretCommand(const std::string& input);

	// Check for the secret Asphodel unlock phrase.
	bool IsAsphodelCommand(const std::string& input);

	// Check for the secret artwork debug activation phrase.
	bool IsArtworkDebugCommand(const std::string& input);

	// Check for the secret developer save activation phrase.
	bool IsDevSaveCommand(const std::string& input);

	// ================= Console Utilities =======================

	// Move the console cursor to a specified column and row.
	void MoveCursor(short column, short row);

	// Retrieve the current console cursor position.
	COORD GetCursorPosition();

	// Clear only the right-hand console display panel.
	void ClearRightPanel();

	// Clear the entire console window.
	void ClearConsoleWindow();

	// Pause the console with an optional continuation prompt.
	void PauseConsoleWindow(bool silent = false);

	// Pause and then clear the console window.
	void Wipe();

	// ================= Console Rendering ========================

	// Capture the console output generated by a function.
	std::string CaptureOutput(
		const std::function<void()>& outputFunction);

	// Render multiline text and return the next available display row.
	short RenderPositionedText(
		const std::string& text,
		short column,
		short startingRow,
		bool trimWhitespace = false,
		const std::string& color = "");

	// ================= Formatting =======================

	// Convert a numeric anomaly ID into its AX designation.
	std::string FormatAnomalyID(int anomalyID);

	// Remove trailing whitespace while preserving leading whitespace.
	void TrimTrailingWhitespace(std::string& text);

	// Attempt to convert a string into a valid integer.
	bool TryParseInteger(const std::string& input, int& result);

	// ================= Input Management =========================

	// Read and validate a numeric menu selection.
	int ReadMenuChoice(bool allow_space_exit = false);
	bool ReadMenuInput(std::string& input, bool allow_space_exit = false);

	// ================= Pagination Utilities =====================

	// Store the calculated boundaries of a paginated list.
	struct PaginationInfo
	{
		int currentPage;
		int totalPages;
		int startIndex;
		int endIndex;
	};

	// Identify the result of a pagination navigation command.
	enum class PaginationResult
	{
		NotNavigation,
		PageChanged,
		BoundaryReached
	};

	// Calculate the valid page and its display boundaries.
	PaginationInfo CalculatePagination(
		int total_items,
		int items_per_page,
		int current_page
	);

	// Process previous-page and next-page commands.
	PaginationResult ProcessPaginationInput(
		const std::string& input,
		int& current_page,
		int total_pages
	);

	// Display consistent pagination navigation controls.
	void DisplayPaginationNavigation(
		const PaginationInfo& pagination,
		short column,
		short& display_row
	);
}
