#pragma once

// ============================================================
// TestingUtilities.h
// Purpose: Declares shared utilities for standardized automated
//          test reporting and diagnostic presentation.
// ============================================================

// ======================== Includes ==========================

#include <string>
#include <sstream>
#include <streambuf>

// ================= Forward Declarations =====================

namespace Testing
{
    struct TestResults;
}

// ===================== Testing Utilities ====================

namespace TestingUtilities
{
    // ================= Output Capture Utility =================

    // Temporarily captures console output and automatically
    // restores the original output stream upon destruction.
    class ScopedOutputCapture
    {
    private:
        // Stores captured console output.
        std::ostringstream capturedOutput;

        // Preserves the original console stream buffer.
        std::streambuf* originalOutput;

    public:
        // Redirects console output to the internal buffer.
        ScopedOutputCapture();

        // Automatically restores the original console output.
        ~ScopedOutputCapture();

        // Prevents copying of the output capture object.
        ScopedOutputCapture(const ScopedOutputCapture&) = delete;

        ScopedOutputCapture& operator=(
            const ScopedOutputCapture&) = delete;

        // Returns the captured console output.
        std::string getOutput() const;
    };

    // ================= Suite Presentation ====================

    // Displays a standardized test suite heading.
    void displayTestSuiteHeader(const std::string& suiteName);

    // Displays a standardized individual test scenario heading.
    void displayTestScenarioHeader(
        const std::string& scenarioName
    );

    // Displays the results of an individual test suite.
    void displayTestSuiteSummary(
        const Testing::TestResults& previousResults,
        const Testing::TestResults& currentResults
    );

    // Displays the overall automated test results.
    void displayOverallTestSummary(
        const Testing::TestResults& results
    );

    // ================= Test Suite Execution =================

    // Defines a pointer to an automated test suite function.
    using TestSuiteFunction = void (*)(Testing::TestResults&);

    // Executes a test suite and displays its individual summary.
    void executeTestSuite(
        TestSuiteFunction testSuite,
        Testing::TestResults& results
    );

    // ================= Test Result Reporting =================

    // Records a test result using the shared results structure.
    void recordTestResult(
        bool testPassed,
        const std::string& testName,
        Testing::TestResults& results
    );

    // Displays a human-readable boolean diagnostic value.
    void displayBooleanDiagnostic(
        const std::string& label,
        bool value
    );

    // Displays an individual numeric diagnostic value.
    void displayNumericDiagnostic(
        const std::string& label,
        int value
    );

    // Displays the transition between two numeric values.
    void displayTransitionDiagnostic(
        const std::string& label,
        int previousValue,
        int currentValue
    );
}