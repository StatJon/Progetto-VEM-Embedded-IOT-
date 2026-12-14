#include <geofence.h>

GeofenceData geofenceDataDrone;

unsigned long lastGeoCheckMs;
const unsigned long GEOCHECK_INTERVAL_MS = 1000;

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

void printGeofenceData(GeofenceData &g)
{
    Serial.print("geofence lat: ");
    Serial.println(g.lat);
    Serial.print("geofence lon: ");
    Serial.println(g.lon);
    Serial.print("geofence radius (meters): ");
    Serial.println(g.radiusM);
}

void geofenceCheckAndAlert(Telemetry &t)
{
    unsigned long nowMs = millis();
    if (nowMs - lastGeoCheckMs >= GEOCHECK_INTERVAL_MS)
    {
        lastGeoCheckMs = nowMs;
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
                t.geofenceAlert = true; // drone is outside
                Serial.print("Distance from geofence center (meters): ");
                Serial.println(distM);
                Serial.println("ALERT: Drone outside the geofenced area");
            }
            else
            {
                t.geofenceAlert = false; // drone is inside
            }
        }
        printGeofenceData(geofenceDataDrone);
    }
}
