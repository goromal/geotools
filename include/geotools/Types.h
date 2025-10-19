#pragma once
#include <vector>
#include <string>

struct RoutePoint
{
    double      lat;
    double      lon;
    double      altitude_msl;
    std::string place_name;
};

struct RouteOption
{
    std::string             name;
    double                  total_distance_km;
    std::vector<RoutePoint> points;
};
