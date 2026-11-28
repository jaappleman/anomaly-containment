
#include "ArchiveInitializer.h"

namespace Archive
{
    // Populate the game archive with all registered anomalies.
    void initializeArchive(AnomalyDatabase& database)
    {
        // Helper for registering a basic anomaly dossier.
        auto addBasicDossier = [&database](
            const std::string& id,
            const std::string& designation)
            {
                AnomalyDossier dossier;

                dossier.id = id;
                dossier.designation = designation;

                database.addDossier(dossier);
            };

        // ================= ANOMALY REGISTRY =================

        addBasicDossier("AX001", "The Whispering Archive");
        addBasicDossier("AX002", "The Forgotten Signal");
        addBasicDossier("AX003", "The Still Tenant");
        addBasicDossier("AX004", "The Shifting Corridor");
        addBasicDossier("AX005", "The Unwound");
        addBasicDossier("AX006", "The Folded Passenger");
        addBasicDossier("AX007", "The New Hire");
        addBasicDossier("AX008", "Asphodel");
        addBasicDossier("AX009", "The Orphaned Vigilante");
        addBasicDossier("AX010", "The Kneeling Ones");
        addBasicDossier("AX011", "The Grasping Shroud");
        addBasicDossier("AX012", "The Screaming Hive");
        addBasicDossier("AX013", "The Faceless Watcher");
        addBasicDossier("AX014", "The Hungry Shadow");
        addBasicDossier("AX015", "The Void Well");
        addBasicDossier("AX016", "The Unit & Its Supervisor");
        addBasicDossier("AX017", "Hinders");
        addBasicDossier("AX018", "The Spliced Drifter");
        addBasicDossier("AX019", "The Memory Thief");
        addBasicDossier("AX020", "The Submerged");
    }
}

