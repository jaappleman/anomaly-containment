#pragma once

// ============================================================
// INCLUDES
// ============================================================

#include "AnomalyDossier.h"


namespace Archive
{
    // ========================================================
    // ANOMALY DOSSIER DISPLAY
    // ========================================================

    // Display a complete anomaly dossier.
    void displayDossier(const AnomalyDossier& dossier);

    // Display a dossier with only research-unlocked information.
    void displayResearchDossier(const AnomalyDossier& dossier);

} // namespace Archive
