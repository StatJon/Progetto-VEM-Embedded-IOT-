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
    // 1st check: if radius is invalid geofence will be deactivated
    if (geofenceDataDrone.radiusM <= 0)
    {
        t.geofenceAlert = false;
    }
    else
    {
        // 2nd check: apply NMEA function to determine geofencing status
        float distM = gps.gprmc_distance_to(geofenceDataDrone.lat, geofenceDataDrone.lon, MTR);
        if (distM > geofenceDataDrone.radiusM)
        {
            t.geofenceAlert = true;   // drone is outside
            Serial.println("ALERT: Drone outside the geofenced area");
        }
        else
        {
            t.geofenceAlert = false;  // drone is inside
        }
    }
}