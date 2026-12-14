#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <NMEA.h>
#include <sensors.h>

/** 
 * Geofence via radious check from a gps position
*/

// -- Structs
struct GeofenceData {
    float lat, lon, radiusM;
};

// -- Globals
extern GeofenceData geofenceDataDrone;

// -- Functions
void resetGeofence();
void updateGeofence(GeofenceData &g);
void printGeofenceData(GeofenceData &g);
void geofenceCheckAndAlert(Telemetry &t);
