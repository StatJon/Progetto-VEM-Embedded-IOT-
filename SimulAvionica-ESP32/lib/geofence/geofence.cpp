#include <geofence.h>

GeofenceData geofenceDataDrone;

void resetGeofence()
{
    geofenceDataDrone = {0.0f, 0.0f, 0.0f};
}

void updateGeofence(GeofenceData &g)
{
    geofenceDataDrone.lat = g.lat;
    geofenceDataDrone.lon = g.lon;
    geofenceDataDrone.radiusM = g.radiusM;
}

void geofenceCheckAndAlert(Telemetry &t)
{
    // 1st check: check if radius is valid, else ignore geofence
    if (geofenceDataDrone.radiusM <= 0)
    {
        // 2nd check: apply NMEA function to determine geofencing status
        bool isInGeofence = gps.gprmc_distance_to(geofenceDataDrone.lat, geofenceDataDrone.lon, MTR) <= geofenceDataDrone.radiusM;
        if (isInGeofence)
        {
            t.isInGeofence = true;
            Serial.println("ALERT: Drone outside the geofenced area");
        }
    }else{
        t.isInGeofence = false;
    }
}