
#pragma once

#include <string>

// Manage the separate anomaly artwork viewer window.
class AnomalyViewer
{
public:

    // Open the viewer and display the supplied artwork.
    static void show(const std::string& artwork);
};
